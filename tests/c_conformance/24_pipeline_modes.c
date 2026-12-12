// 24_pipeline_modes.c — Exercises -E, -fsyntax-only, -S (.kir), -c (.o/.obj), --verify, -O2
#define PIPELINE_VAL 42
int compute_answer(int x) {
    return x + PIPELINE_VAL;
}
int main(void) {
    return (compute_answer(8) == 50) ? 0 : 1;
}
