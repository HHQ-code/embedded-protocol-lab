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

    /* 1. 初始化 */
    rb_init(&rb, storage, 8);
    CHECK(rb_used(&rb) == 0, "初始化 used == 0");
    CHECK(rb_free(&rb) == 8, "初始化 free == 8");
    CHECK(rb_get(&rb, &v) == -1, "空时 get 返回 -1");

    /* 2. 写一个读一个 */
    CHECK(rb_put(&rb, 0x11) == 0, "put 0x11");
    CHECK(rb_used(&rb) == 1, "used == 1");
    CHECK(rb_get(&rb, &v) == 0 && v == 0x11, "get 读回 0x11");

    /* 3. 写满 8 个 */
    for (int i = 0; i < 8; i++) {
        rb_put(&rb, (uint8_t)i);
    }
    CHECK(rb_used(&rb) == 8, "写满后 used == 8");
    CHECK(rb_free(&rb) == 0, "写满后 free == 0");

    /* 4. 满时再写 */
    CHECK(rb_put(&rb, 0xFF) == -1, "满时 put 返回 -1");
    CHECK(rb_used(&rb) == 8, "满时 put 后 used 仍为 8");

    /* 5. 读空 */
    for (int i = 0; i < 8; i++) {
        rb_get(&rb, &v);
    }
    CHECK(rb_used(&rb) == 0, "读空后 used == 0");
    CHECK(rb_free(&rb) == 8, "读空后 free == 8");

    /* 6. 回绕后再写一个 */
    rb_put(&rb, 0xAA);
    CHECK(rb_get(&rb, &v) == 0 && v == 0xAA, "回绕后仍能正确读写");

    /* 7. 批量写读 */
    uint8_t wbuf[5] = {10,20,30,40,50};
    uint8_t rbuf[5] = {0};

    rb_init(&rb, storage, 8);
    CHECK(rb_write(&rb, wbuf, 5) == 5, "批量写 5 个字节");
    CHECK(rb_used(&rb) == 5, "批量写后 used == 5");
    CHECK(rb_read(&rb, rbuf, 5) == 5, "批量读 5 个字节");
    CHECK(rbuf[0] == 10 && rbuf[4] == 50, "批量读内容正确");

    /* 8. 空间不足，只写一部分 */
    rb_init(&rb, storage, 8);
    rb_write(&rb, wbuf, 5);
    uint8_t big[8] = {1,2,3,4,5,6,7,8};
    CHECK(rb_write(&rb, big, 8) == 3, "只剩 3 格时只写 3 个");

    /* 9. 跨回绕批量写 */
    rb_init(&rb, storage, 8);
    rb_write(&rb, wbuf, 5);
    rb_read(&rb, rbuf, 3);
    uint8_t more[6] = {1,2,3,4,5,6};
    CHECK(rb_write(&rb, more, 6) == 6, "跨回绕写 6 个");
    CHECK(rb_used(&rb) == 8, "跨回绕后已满");

    printf("\n%s\n", failed ? "有失败用例" : "全部通过");
    return failed ? 1 : 0;
}