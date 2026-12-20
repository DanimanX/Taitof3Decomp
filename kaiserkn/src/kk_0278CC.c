/* ROM 0x0278CC: task segment; initializes two 0x70-longword buffers at 0x41A38C/0x41A1C8 and copies them into gfx RAM 0x628600/0x62A600 each frame (forward if A5-0x7EFA==0, backward otherwise). */
#include "kk_auto.h"

int Kk_0278CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, a2, a4, a6;
    uint16_t d0w, d3w;

    switch (r->pc) {
    case 0x0278CCu:
        goto L_0278CC;
    case 0x0278FCu:
        goto L_0278FC;
    case 0x02792Cu:
        goto L_02792C;
    default:
        return -1;
    }

L_0278CC:
    r->d[1] = 0x00800080u;                                         /* 0x0278CC move.l #$800080, d1 */
    r->d[2] = 0x003F003Fu;                                         /* 0x0278D2 move.l #$3f003f, d2 */
    a1 = 0x0041A38Cu;                                              /* 0x0278D8 lea.l $41a38c.l, a1 */
    a2 = a1 - 0x01C4u;                                             /* 0x0278DE lea.l -$1c4(a1), a2 */
    d3w = 0x006Fu;                                                 /* 0x0278E2 move.w #$6f, d3 */
    for (;;) {
        wr32(m, a1, r->d[1]);                                      /* 0x0278E6 move.l d1, (a1)+ */
        a1 += 4u;
        wr32(m, a2, r->d[2]);                                      /* 0x0278E8 move.l d2, (a2)+ */
        a2 += 4u;
        d3w = (uint16_t)(d3w - 1u);                                /* 0x0278EA dbra d3, $278e6 */
        if (d3w == 0xFFFFu) {
            break;
        }
    }
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[3] = set_word(r->d[3], d3w);
    if (rd8(m, a5 - 0x7EFAu) != 0u) {                              /* 0x0278EE..0x0278F2 tst.b -$7efa(a5) ; bne.b $27924 */
        goto L_027924;
    }

L_0278F4:
    /* 0x0278F4..0x0278F8 (no capture reaches it yet) */
    push_word(m, r, 1u);
    push_long(m, r, 0x000278FCu);
    r->pc = 0x000A86u;
    return 0;

L_0278FC:
    /* 0x0278FC..0x027922 (no capture reaches it yet) */
    r->a[7] += 2u;
    a1 = 0x00628600u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);
    a2 = a1 + 0x2000u;
    a4 = 0x0041A38Cu;
    a6 = a4 - 0x01C4u;
    d0w = 0x006Fu;
    for (;;) {
        wr32(m, a1, rd32(m, a4));
        a4 += 4u;
        a1 += 4u;
        wr32(m, a2, rd32(m, a6));
        a6 += 4u;
        a2 += 4u;
        d0w = (uint16_t)(d0w - 1u);
        if (d0w == 0xFFFFu) {
            break;
        }
    }
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[4] = a4;
    r->a[6] = a6;
    r->d[0] = set_word(r->d[0], d0w);
    goto L_0278F4;

L_027924:
    push_word(m, r, 1u);                                           /* 0x027924 move.w #$1, -(a7) */
    push_long(m, r, 0x0002792Cu);                                  /* 0x027928 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_02792C:
    r->a[7] += 2u;                                                 /* 0x02792C addq.l #$2, a7 */
    a1 = 0x00628600u;                                              /* 0x02792E lea.l $628600.l, a1 */
    d0w = (uint16_t)(rd16(m, a5 - 0x7EF8u) + 0x01C0u);             /* 0x027934..0x027938 move.w -$7ef8(a5), d0 ; addi.w #$1c0, d0 */
    a1 += (uint32_t)(int32_t)(int16_t)d0w;                         /* 0x02793C adda.w d0, a1 */
    a2 = a1 + 0x2000u;                                             /* 0x02793E lea.l $2000(a1), a2 */
    a4 = 0x0041A54Cu;                                              /* 0x027942 lea.l $41a54c.l, a4 */
    a6 = a4 - 0x01C4u;                                             /* 0x027948 lea.l -$1c4(a4), a6 */
    d0w = 0x006Fu;                                                 /* 0x02794C move.w #$6f, d0 */
    for (;;) {
        a4 -= 4u;
        a1 -= 4u;
        wr32(m, a1, rd32(m, a4));                                  /* 0x027950 move.l -(a4), -(a1) */
        a6 -= 4u;
        a2 -= 4u;
        wr32(m, a2, rd32(m, a6));                                  /* 0x027952 move.l -(a6), -(a2) */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x027954 dbra d0, $27950 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[4] = a4;
    r->a[6] = a6;
    r->d[0] = set_word(r->d[0], d0w);
    goto L_027924;
}
