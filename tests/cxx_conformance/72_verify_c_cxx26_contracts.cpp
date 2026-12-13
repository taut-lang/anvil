int safe_div_inc(int a, int b)
    pre(b > 0)
    pre(a >= 0 && a < 1000000)
    post(r: r >= 1)
{
    contract_assert(b != 0);
    return a / b + 1;
}

int buggy_post(int a, int b)
    pre(a >= 0 && a < 1000 && b >= 0)
    post(r: r > a)
{
    return a + (b & 1);
}
