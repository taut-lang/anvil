#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"

int main(void) {
    const char *src =
        "{\"compiler\":\"Anvil\",\"version\":3,\"verified\":true,\"zero_llvm\":true,"
        "\"pi\":3.14159,\"targets\":[\"darwin-arm64\",\"linux-x86_64\",\"linux-arm64\",\"windows-x86_64\"],"
        "\"scores\":[10,20,30,40,50],\"nested\":{\"ok\":true,\"escaped\":\"hi\\n\\\"cJSON\\\"\"}}";

    cJSON *root = cJSON_Parse(src);
    if (root == NULL) {
        printf("PARSE_FAIL\n");
        return 1;
    }

    cJSON *comp = cJSON_GetObjectItemCaseSensitive(root, "compiler");
    cJSON *ver = cJSON_GetObjectItemCaseSensitive(root, "version");
    cJSON *targets = cJSON_GetObjectItemCaseSensitive(root, "targets");
    cJSON *scores = cJSON_GetObjectItemCaseSensitive(root, "scores");
    cJSON *nested = cJSON_GetObjectItemCaseSensitive(root, "nested");
    cJSON *esc = cJSON_GetObjectItemCaseSensitive(nested, "escaped");

    int sum = 0;
    cJSON *item = NULL;
    cJSON_ArrayForEach(item, scores) {
        sum += item->valueint;
    }

    cJSON_AddNumberToObject(root, "sum", (double)sum);
    cJSON_AddStringToObject(root, "status", "ok");

    char *printed = cJSON_PrintUnformatted(root);
    cJSON *reparsed = cJSON_Parse(printed);
    int eq = cJSON_Compare(root, reparsed, 1);

    printf("cjson:comp=%s,ver=%d,ntgt=%d,sum=%d,eq=%d,elen=%d,plen=%d\n",
           comp->valuestring,
           ver->valueint,
           cJSON_GetArraySize(targets),
           sum,
           eq,
           (int)strlen(esc->valuestring),
           (int)strlen(printed));

    free(printed);
    cJSON_Delete(reparsed);
    cJSON_Delete(root);
    return eq ? 0 : 2;
}
