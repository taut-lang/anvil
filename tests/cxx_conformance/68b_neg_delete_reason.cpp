struct Api {
    static void legacy(int) = delete("use modern_api instead");
};

int main(void) {
    Api::legacy(1);
    return 0;
}
