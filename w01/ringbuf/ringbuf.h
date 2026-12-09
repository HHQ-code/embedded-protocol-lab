#ifndef RINGBUF_H
#define RINGBUF_H

#include <stdint.h>

typedef struct {
    uint8_t          *buf;    /* 底层存储，由调用者提供 */
    uint32_t          mask;   /* size - 1，要求 size 是 2 的幂 */
    volatile uint32_t wr;     /* 写指针，只由生产者改 */
    volatile uint32_t rd;     /* 读指针，只由消费者改 */
} ring_t;

void     rb_init(ring_t *r, uint8_t *buf, uint32_t size);
int      rb_put(ring_t *r, uint8_t b);      /* 成功返回 0，满返回 -1 */
int      rb_get(ring_t *r, uint8_t *out);   /* 成功返回 0，空返回 -1 */
uint32_t rb_used(const ring_t *r);          /* 已存元素个数 */
uint32_t rb_free(const ring_t *r);          /* 剩余空间 */
uint32_t rb_write(ring_t *r, const uint8_t *data, uint32_t len);
uint32_t rb_read(ring_t *r, uint8_t *out, uint32_t len);
#endif