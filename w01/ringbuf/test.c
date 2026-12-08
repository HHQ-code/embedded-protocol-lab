#include <stdio.h>
#include "ringbuf.h"

static int failed = 0;

#define CHECK(cond, msg) do {                          \
    if (cond) { printf("ok   %s\n", msg); }            \
    else      { printf("FAIL %s\n", msg); failed++; }  \
} while (0)

int main(void)
{
    uint8_t storage[8];
    ring_t  rb;
    uint8_t v;

    rb_init(&rb, storage, 8);

    /* 1. 初始化后为空 */
    CHECK(rb_used(&rb) == 0, "初始化 used == 0");
    CHECK(rb_free(&rb) == 8, "初始化 free == 8");
    CHECK(rb_get(&rb, &v) == -1, "空时 get 返回 -1");

    /* 2. 写一个读一个 */
    CHECK(rb_put(&rb, 0x11) == 0, "put 0x11");
    CHECK(rb_used(&rb) == 1, "used == 1");
    CHECK(rb_get(&rb, &v) == 0 && v == 0x11, "get 读回 0x11");

    /* 3. 写满 8 个（此时 wr 已越过 8，会触发回绕） */
    for (int i = 0; i < 8; i++) {
        rb_put(&rb, (uint8_t)i);
    }
    CHECK(rb_used(&rb) == 8, "写满后 used == 8");
    CHECK(rb_free(&rb) == 0, "写满后 free == 0");

    /* 4. 满时再写，必须失败且不改状态 */
    CHECK(rb_put(&rb, 0xFF) == -1, "满时 put 返回 -1");
    CHECK(rb_used(&rb) == 8, "满时 put 后 used 仍为 8");

    /* 5. 读空 8 个 */
    for (int i = 0; i < 8; i++) {
        rb_get(&rb, &v);
    }
    CHECK(rb_used(&rb) == 0, "读空后 used == 0");
    CHECK(rb_free(&rb) == 8, "读空后 free == 8");

    /* 6. 再写一个，验证回绕后仍正确 */
    rb_put(&rb, 0xAA);
    CHECK(rb_get(&rb, &v) == 0 && v == 0xAA, "回绕后仍能正确读写");

    printf("\n%s\n", failed ? "有失败用例" : "全部通过");
    return failed ? 1 : 0;
}