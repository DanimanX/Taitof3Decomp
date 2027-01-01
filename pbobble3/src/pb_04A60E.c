/* ROM 0x04A60E: outer/inner tilemap grid loop into plane 0x613000 via unrelocated 0x005430 (mid-0x0053A0). */
#include "pb_auto.h"

int Pb_04A60E(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint32_t d0 = r->d[0];
        uint16_t d3w;

        r->d[1] = set_word(r->d[1], (uint16_t)d0);  /* 0x04A60E move.w d0, d1 */
        d0 = (d0 >> 16) | (d0 << 16);               /* 0x04A610 swap d0 */
        r->d[3] = set_word(r->d[3], (uint16_t)d0);  /* 0x04A612 move.w d0, d3 */
        d0 = (d0 >> 16) | (d0 << 16);               /* 0x04A614 swap d0 */
        r->d[0] = d0;

        for (;;) {
            uint32_t save_sp = r->a[7] - 8u;
            int16_t d1w, d2w;
            uint32_t vram;
            int rc;

            r->a[7] = save_sp;                      /* 0x04A616 movem.l d1-d2, -(a7) */
            wr32(m, save_sp + 0u, r->d[1]);
            wr32(m, save_sp + 4u, r->d[2]);

            push_word(m, r, 0u);                    /* 0x04A61A clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x04A61C clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x04A61E clr.w -(a7) */
            push_word(m, r, (uint16_t)r->d[5]);     /* 0x04A620 move.w d5, -(a7) */

            d1w = (int16_t)((int16_t)(uint16_t)r->d[1] << 2); /* 0x04A622 asl.w #$2, d1 */
            d2w = (int16_t)((int16_t)(uint16_t)r->d[2] << 7); /* 0x04A624 asl.w #$7, d2 */
            r->d[2] = set_word(r->d[2], (uint16_t)d2w);
            d1w = (int16_t)(d1w + d2w);             /* 0x04A626 add.w d2, d1 */
            vram = (uint32_t)(int32_t)d1w;          /* 0x04A628 ext.l d1 */
            vram += 0x00613000u;                    /* 0x04A62A addi.l #$613000, d1 */
            r->d[1] = vram;

            push_long(m, r, vram);                  /* 0x04A630 move.l d1, -(a7) */
            push_long(m, r, r->a[0]);               /* 0x04A632 move.l a0, -(a7) */
            push_long(m, r, 0x0004A63Au);           /* 0x04A634 jsr $5430.l */
            rc = Pb_005430(m, r);
            if (rc < 0) {
                return rc;
            }

            r->a[7] += 16u;                         /* 0x04A63A lea.l $10(a7), a7 */
            r->d[1] = rd32(m, r->a[7] + 0u);        /* 0x04A63E movem.l (a7)+, d1-d2 */
            r->d[2] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[6])); /* 0x04A642 add.w d6, d1 */

            d3w = (uint16_t)r->d[3];
            if (d3w == 0u) {                        /* 0x04A644 dbra d3, $4a616 */
                r->d[3] = set_word(r->d[3], 0xFFFFu);
                break;
            }
            r->d[3] = set_word(r->d[3], (uint16_t)(d3w - 1u));
        }

        r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16); /* 0x04A648 swap d6 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[6])); /* 0x04A64A add.w d6, d2 */
        r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16); /* 0x04A64C swap d6 */

        if ((uint16_t)r->d[4] == 0u) {              /* 0x04A64E dbra d4, $4a60e */
            r->d[4] = set_word(r->d[4], 0xFFFFu);
            break;
        }
        r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] - 1u));
    }

    r->a[7] += 4u;                                  /* 0x04A652 rts */
    return 0;
}
