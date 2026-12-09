#include <stdint.h>
#include "ringbuf.h"

void rb_init(ring_t *r, uint8_t *buf, uint32_t size)
{
    r->buf  = buf;
    r->mask = size - 1;
    r->wr   = 0;
    r->rd   = 0;
}
uint32_t rb_used(const ring_t *r)
{
    uint32_t wr=r->wr;
    uint32_t rd=r->rd;
    uint32_t used=wr-rd;
    return used;
}
uint32_t rb_free(const ring_t *r)
{
    uint32_t out=r->mask+1-rb_used(r);
    return out;
}
int rb_put(ring_t *r, uint8_t b)
{
    if (rb_free(r) == 0) {
        return -1;                 
    }

    r->buf[r->wr & r->mask] = b;   
    r->wr = r->wr + 1;             

    return 0;
}
int      rb_get(ring_t *r, uint8_t *out)
{
    if (rb_used(r)==0){
        return -1;
    }
    *out=r->buf[r->rd&r->mask];
    r->rd+=1;
    return 0;
}
uint32_t rb_write(ring_t *r, const uint8_t *data, uint32_t len)
{
    uint32_t n = rb_free(r);

    if (len > n) {
        len = n;                     /* 写不下就截断 */
    }

    for (uint32_t i = 0; i < len; i++) {
        r->buf[r->wr & r->mask] = data[i];
        r->wr = r->wr + 1;
    }

    return len;
}

uint32_t rb_read(ring_t *r, uint8_t *out, uint32_t len)
{
    uint32_t n = rb_used(r);

    if (len > n) {
        len = n;                     /* 不够读就截断 */
    }

    for (uint32_t i = 0; i < len; i++) {
        out[i] = r->buf[r->rd & r->mask];
        r->rd = r->rd + 1;
    }

    return len;
}