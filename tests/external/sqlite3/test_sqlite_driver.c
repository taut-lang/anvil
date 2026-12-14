/* tests/external/sqlite3/test_sqlite_driver.c
 *
 * Cross-platform SQL integration driver against 100% unmodified upstream
 * public-domain SQLite 3.7.17 amalgamation (`sqlite3.c`, 140,425 LOC).
 *
 * Exercises:
 *   - CREATE TABLE, CREATE INDEX, BEGIN/COMMIT, BEGIN/ROLLBACK
 *   - Prepared statements (`sqlite3_prepare_v2`, `sqlite3_bind_int`, `sqlite3_bind_text`)
 *   - INSERT, UPDATE, DELETE, LEFT JOIN, GROUP BY, HAVING, ORDER BY, COALESCE(SUM(...))
 *   - Subqueries, aggregate functions, PRAGMA integrity_check
 *   - Deterministic bit-exact stdout parity between Carve (Zero-LLVM Kova) and host `cc -O2`.
 */
#include <stdio.h>
#include <string.h>
#include "sqlite3.h"

#ifdef SQLITE_OS_OTHER
/* Minimal portable SQLITE_OS_OTHER VFS for `:memory:` databases across macOS/Linux/Windows. */
static int mem_open(sqlite3_vfs *vfs, const char *name, sqlite3_file *f, int flags, int *out_flags) {
    (void)vfs; (void)name; (void)f; (void)flags; (void)out_flags;
    return SQLITE_CANTOPEN;
}
static int mem_delete(sqlite3_vfs *vfs, const char *name, int sync_dir) {
    (void)vfs; (void)name; (void)sync_dir; return SQLITE_OK;
}
static int mem_access(sqlite3_vfs *vfs, const char *name, int flags, int *res) {
    (void)vfs; (void)name; (void)flags; *res = 0; return SQLITE_OK;
}
static int mem_fullpathname(sqlite3_vfs *vfs, const char *name, int n_out, char *z_out) {
    (void)vfs;
    int i = 0;
    while (i + 1 < n_out && name && name[i]) { z_out[i] = name[i]; i++; }
    if (n_out > 0) z_out[i] = '\0';
    return SQLITE_OK;
}
static int mem_randomness(sqlite3_vfs *vfs, int n_byte, char *z_out) {
    (void)vfs;
    for (int i = 0; i < n_byte; i++) z_out[i] = (char)(0x5Au ^ (i * 17));
    return n_byte;
}
static int mem_sleep(sqlite3_vfs *vfs, int usec) { (void)vfs; (void)usec; return 0; }
static int mem_current_time(sqlite3_vfs *vfs, double *t) {
    (void)vfs; *t = 2460000.5; return SQLITE_OK;
}
static int mem_last_error(sqlite3_vfs *vfs, int n, char *buf) {
    (void)vfs; (void)n; (void)buf; return 0;
}
static int mem_current_time_int64(sqlite3_vfs *vfs, sqlite3_int64 *t) {
    (void)vfs; *t = 212544000000LL; return SQLITE_OK;
}

static sqlite3_vfs g_carve_mem_vfs = {
    2,                       /* iVersion */
    0,                       /* szOsFile */
    256,                     /* mxPathname */
    0,                       /* pNext */
    "carve-mem",             /* zName */
    0,                       /* pAppData */
    mem_open,
    mem_delete,
    mem_access,
    mem_fullpathname,
    0, 0, 0, 0,              /* dlOpen/dlError/dlSym/dlClose */
    mem_randomness,
    mem_sleep,
    mem_current_time,
    mem_last_error,
    mem_current_time_int64
};

int sqlite3_os_init(void) {
    return sqlite3_vfs_register(&g_carve_mem_vfs, 1);
}
int sqlite3_os_end(void) {
    return SQLITE_OK;
}
#endif

static void run_sql(sqlite3 *db, const char *sql) {
    char *err = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &err);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL ERR (%d): %s\n", rc, err ? err : "?");
        if (err) sqlite3_free(err);
    }
}

int main(void) {
    sqlite3 *db = 0;
    int rc = sqlite3_open(":memory:", &db);
    if (rc != SQLITE_OK) {
        printf("open_fail=%d\n", rc);
        return 1;
    }

    run_sql(db, "CREATE TABLE users(id INTEGER PRIMARY KEY, name TEXT NOT NULL, score INT);");
    run_sql(db, "CREATE TABLE orders(oid INTEGER PRIMARY KEY, uid INT, amount INT, tag TEXT);");
    run_sql(db, "CREATE INDEX idx_orders_uid ON orders(uid);");

    /* Insert via transaction + parameterized prepared statement */
    run_sql(db, "BEGIN;");
    sqlite3_stmt *ins = 0;
    rc = sqlite3_prepare_v2(db, "INSERT INTO users(id, name, score) VALUES(?, ?, ?);", -1, &ins, 0);
    if (rc != SQLITE_OK) { printf("ins_prep=%d\n", rc); return 2; }
    const char *names[4] = { "alice", "bob", "carol", "dave" };
    int scores[4] = { 90, 75, 95, 60 };
    for (int i = 0; i < 4; i++) {
        sqlite3_reset(ins);
        sqlite3_bind_int(ins, 1, i + 1);
        sqlite3_bind_text(ins, 2, names[i], -1, SQLITE_STATIC);
        sqlite3_bind_int(ins, 3, scores[i]);
        if (sqlite3_step(ins) != SQLITE_DONE) { printf("ins_step=%d\n", i); return 3; }
    }
    sqlite3_finalize(ins);
    run_sql(db, "INSERT INTO orders VALUES(10,1,120,'a'),(11,1,80,'b'),(12,2,50,'a'),(13,3,300,'c'),(14,3,45,'b'),(15,2,25,'d');");
    run_sql(db, "UPDATE orders SET amount = amount + 5 WHERE oid = 12;");
    run_sql(db, "DELETE FROM orders WHERE oid = 15;");
    run_sql(db, "COMMIT;");

    /* Verify transaction ROLLBACK isolates uncommitted writes */
    run_sql(db, "BEGIN;");
    run_sql(db, "INSERT INTO users VALUES(99,'ghost',999);");
    run_sql(db, "DELETE FROM orders WHERE uid = 1;");
    run_sql(db, "ROLLBACK;");

    /* Analytical query: LEFT JOIN + GROUP BY + ORDER BY + COALESCE */
    sqlite3_stmt *st = 0;
    const char *q =
        "SELECT u.name, COUNT(o.oid), COALESCE(SUM(o.amount),0), u.score "
        "FROM users u LEFT JOIN orders o ON u.id = o.uid "
        "GROUP BY u.id ORDER BY COALESCE(SUM(o.amount),0) DESC, u.id ASC;";
    rc = sqlite3_prepare_v2(db, q, -1, &st, 0);
    if (rc != SQLITE_OK) {
        printf("prep_fail=%d %s\n", rc, sqlite3_errmsg(db));
        return 4;
    }
    printf("sqlite:%s|", sqlite3_libversion());
    while (sqlite3_step(st) == SQLITE_ROW) {
        const unsigned char *nm = sqlite3_column_text(st, 0);
        int cnt = sqlite3_column_int(st, 1);
        int tot = sqlite3_column_int(st, 2);
        int sc = sqlite3_column_int(st, 3);
        printf("%s:%d:%d:%d;", nm ? (const char *)nm : "", cnt, tot, sc);
    }
    sqlite3_finalize(st);

    /* Subquery + HAVING check */
    rc = sqlite3_prepare_v2(
        db,
        "SELECT COUNT(*) FROM (SELECT uid, SUM(amount) AS s FROM orders GROUP BY uid HAVING s >= 100);",
        -1, &st, 0
    );
    int hi_cnt = -1;
    if (rc == SQLITE_OK && sqlite3_step(st) == SQLITE_ROW) {
        hi_cnt = sqlite3_column_int(st, 0);
    }
    sqlite3_finalize(st);
    printf("hi=%d|", hi_cnt);

    /* B-tree & page integrity check */
    rc = sqlite3_prepare_v2(db, "PRAGMA integrity_check;", -1, &st, 0);
    if (rc == SQLITE_OK && sqlite3_step(st) == SQLITE_ROW) {
        printf("ic=%s\n", (const char *)sqlite3_column_text(st, 0));
    }
    sqlite3_finalize(st);
    sqlite3_close(db);
    return 0;
}
