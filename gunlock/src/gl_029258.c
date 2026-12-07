/* ROM 0x029258: sort 32-bit sprite/object entries at A5-0x2910 ascending by low 16-bit key */
#include "gl_auto.h"

static void write_d0_d7(const f3mem_t *m, f3regs_t *r)
{
    int i;
    uint32_t addr = r->a[2] + 0x20u;

    /* movem.l d0-d7,-(a4) stores d7..d0 from high to low address */
    for (i = 7; i >= 0; i--) {
        addr -= 4u;
        wr32(m, addr, r->d[i]);
    }
    r->a[4] = addr;
}

int Gl_029258(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint16_t d1w;
    int i;
    int j;

    /* 0x029258 move.w -$291a(a5),d0 ; bmi.w $2941c */
    d0w = rd16(m, r->a[5] - 0x291Au);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {
        /* 0x02941C rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x029260..0x02926A */
    d0w = (uint16_t)((d0w + 1u) * 4u);
    r->a[0] = (r->a[5] - 0x2910u) + (uint32_t)(int32_t)(int16_t)d0w;

    /* 0x02926C..0x029280 append 8 sentinel entries 0x0000FFFF */
    r->d[0] = 0x0000FFFFu;
    for (i = 0; i < 8; i++) {
        wr32(m, r->a[0], r->d[0]);
        r->a[0] += 4u;
    }

    /* 0x029282..0x02929C */
    r->a[4] = r->a[5] - 0x2910u;
    d0w = rd16(m, r->a[5] - 0x291Au);
    d1w = (uint16_t)(d0w * 4u);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[3] = r->a[4] + (uint32_t)(int32_t)(int16_t)d1w;

    d0w = (uint16_t)(((uint16_t)(d0w + 8u) >> 3) - 1u);
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, r->d[0]);

    for (;;) {
        uint32_t rem;

        /* 0x02929E lea.l (a4),a2 ; movem.l (a4)+,d0-d7 */
        r->a[2] = r->a[4];
        for (i = 0; i < 8; i++) {
            r->d[i] = rd32(m, r->a[4]);
            r->a[4] += 4u;
        }

        /* 0x0292A4..0x02934A sort d0..d7 ascending by low 16-bit unsigned key */
        for (i = 0; i < 7; i++) {
            for (j = i + 1; j < 8; j++) {
                if ((uint16_t)r->d[i] > (uint16_t)r->d[j]) {
                    uint32_t tmp = r->d[i];
                    r->d[i] = r->d[j];
                    r->d[j] = tmp;
                }
            }
        }

        /* 0x02934C subq.l #$1,(a7) ; bmi.w $29412 */
        rem = rd32(m, r->a[7]) - 1u;
        wr32(m, r->a[7], rem);
        if ((int32_t)rem < 0) {
            break;
        }

        /* 0x029352..0x0293FE scan remaining entries up to a3 */
        do {
            uint16_t key;

            r->a[4] += 2u;
            key = rd16(m, r->a[4]);
            r->a[4] += 2u;

            if ((uint16_t)r->d[7] > key) {
                uint32_t v = rd32(m, r->a[4] - 4u);
                int pos = 7;

                r->a[0] = v;
                wr32(m, r->a[4] - 4u, r->d[7]);

                if ((uint16_t)r->d[3] > (uint16_t)v) {
                    if ((uint16_t)r->d[0] > (uint16_t)v) {
                        pos = 0;
                    } else if ((uint16_t)r->d[1] > (uint16_t)v) {
                        pos = 1;
                    } else if ((uint16_t)r->d[2] > (uint16_t)v) {
                        pos = 2;
                    } else {
                        pos = 3;
                    }
                } else {
                    if ((uint16_t)r->d[4] > (uint16_t)v) {
                        pos = 4;
                    } else if ((uint16_t)r->d[5] > (uint16_t)v) {
                        pos = 5;
                    } else if ((uint16_t)r->d[6] > (uint16_t)v) {
                        pos = 6;
                    }
                }
                for (i = 7; i > pos; i--) {
                    r->d[i] = r->d[i - 1];
                }
                r->d[pos] = v;
            }
        } while (r->a[4] <= r->a[3]);

        /* 0x029402..0x02940E */
        write_d0_d7(m, r);
        r->a[4] = r->a[2] + 0x20u;
    }

    /* 0x029412..0x02941C */
    write_d0_d7(m, r);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}
