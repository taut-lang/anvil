#include <stdio.h>
static const char *P;
static int parse_expr(void);
static int parse_atom(void) {
    if (*P == '(') { P++; int v = parse_expr(); if (*P == ')') P++; return v; }
    int v = 0;
    while (*P >= '0' && *P <= '9') { v = v * 10 + (*P - '0'); P++; }
    return v;
}
static int parse_term(void) {
    int v = parse_atom();
    while (*P == '*' || *P == '/') { char op = *P++; int r = parse_atom(); v = op == '*' ? v * r : v / r; }
    return v;
}
static int parse_expr(void) {
    int v = parse_term();
    while (*P == '+' || *P == '-') { char op = *P++; int r = parse_term(); v = op == '+' ? v + r : v - r; }
    return v;
}
int main(void) {
    P = "(2+3)*4+(18-6)/3";
    printf("t192:%d\n", parse_expr());
    return 0;
}
