/* ROM 0x03D5E0: task: alternate between two 0x8000-byte sprite list buffers (0x603430 / 0x60B430), clearing the used entries of the back one every frame. */
#include "kk_auto.h"

int Kk_03D5E0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0003D5E0u: goto L_03D5E0;
    case 0x0003D608u: goto L_03D608;
    default: return -1;
    }

L_03D5E0:
    r->a[2] = 0x00603430u;                                              /* 0x03D5E0 lea $603430.l,a2 */
    r->a[3] = r->a[2] + 0x8000u;                                        /* 0x03D5E6 lea ($8000,a2),a3 */
    r->d[2] = r->a[2];                                                  /* 0x03D5EE move.l a2,d2 */
    r->d[3] = r->a[3];                                                  /* 0x03D5F0 move.l a3,d3 */
    if (r->d[2] < rd32(m, r->a[5] - 0x7EA4u)) goto L_03D5FC;            /* 0x03D5F2 cmp.l -$7ea4(a5),d2; 0x03D5F6 bcs $3d5fc */
L_03D5F8:
    { uint32_t v = r->d[3]; r->d[3] = r->d[2]; r->d[2] = v; }           /* 0x03D5F8 exg d3,d2 */
    { uint32_t v = r->a[3]; r->a[3] = r->a[2]; r->a[2] = v; }           /* 0x03D5FA exg a3,a2 */
L_03D5FC:
    wr32(m, r->a[5] + 0x4548u, r->a[2]);                                /* 0x03D5FC move.l a2,$4548(a5) */
    push_word(m, r, 0x0001u);                                           /* 0x03D600 move.w #$1,-(a7) */
    push_long(m, r, 0x0003D608u); r->pc = 0x00000A86u; return 0;        /* 0x03D604 jsr $a86.w */
L_03D608:
    r->a[7] += 2u;                                                      /* 0x03D608 addq.l #2,a7 */
    r->d[0] = rd32(m, r->a[5] + 0x4548u);                               /* 0x03D60A move.l $4548(a5),d0 */
    r->d[0] = r->d[0] - r->d[2];                                        /* 0x03D60E sub.l d2,d0 */
    if (r->d[0] + r->d[2] > r->d[2]) goto L_03D618;                     /* 0x03D610 bhi $3d618: cond hi on v */
    r->d[2] = r->d[2] + r->d[0];                                        /* 0x03D614 add.l d0,d2 */
    goto L_03D5F8;                                                      /* 0x03D616 bra $3d5f8 */
L_03D618:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 4));    /* 0x03D618 lsr.w #4,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x03D61A subq.w #1,d0 */
    r->a[0] = r->d[2];                                                  /* 0x03D61C movea.l d2,a0 */
L_03D61E:
    wr32(m, r->a[0], 0u);                                               /* 0x03D61E clr.l (a0) */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D620 lea $10(a0),a0 */
    wr16(m, r->a[0] - 0x8u, 0u);                                        /* 0x03D624 clr.w -$8(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));              /* 0x03D628 dbra d0,$3d61e */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_03D61E;                    /* dbra taken */
    r->d[2] = r->a[0];                                                  /* 0x03D62C move.l a0,d2 */
    goto L_03D5F8;                                                      /* 0x03D62E bra $3d5f8 */
}
