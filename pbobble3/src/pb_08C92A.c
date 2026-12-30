/* ROM 0x08C92A: if bit 6 of A5+0x2EDC is set, run all active callbacks in the 4-slot table at A5+0x2E1C. */
#include "pb_auto.h"

/* ROM 0x08C98A: iterate the 4 slots (stride 0x30) at A5+0x2E1C and call each non-null callback (A4). */
static int sub_08C98A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 52u;
    uint32_t a4 = a5 + 0x2E1Cu;                      /* 0x08C98E lea.l $2e1c(a5),a4 */
    uint32_t d7 = set_word(r->d[7], 3u);            /* 0x08C992 move.w #$3,d7 */

    r->a[7] = save_sp;                              /* 0x08C98A movem.l d0-d7/a0-a4,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);
    wr32(m, save_sp + 40u, r->a[2]);
    wr32(m, save_sp + 44u, r->a[3]);
    wr32(m, save_sp + 48u, r->a[4]);

    for (;;) {
        uint32_t fn;
        uint16_t cnt;

        push_long(m, r, d7);                        /* 0x08C996 movem.l d7,-(a7) */
        fn = rd32(m, a4);                           /* 0x08C99A move.l (a4),d0 */
        r->d[0] = fn;
        if (fn != 0u) {                             /* 0x08C99C beq.b $8c9a2 */
            r->a[0] = fn;                           /* 0x08C99E movea.l d0,a0 */
            r->d[7] = d7;
            r->a[4] = a4;
            push_long(m, r, 0x0008C9A2u);           /* 0x08C9A0 jsr (a0) */
            if (fn == 0x0008CA30u) {
                if (Pb_08CA30(m, r) < 0) {
                    return -1;
                }
            } else {
                return -1;
            }
        }
        d7 = rd32(m, r->a[7]);                      /* 0x08C9A2 movem.l (a7)+,d7 */
        r->a[7] += 4u;
        a4 += 0x30u;                                /* 0x08C9A6 lea.l $30(a4),a4 */
        cnt = (uint16_t)(d7 - 1u);                  /* 0x08C9AA dbra d7,$8c996 */
        d7 = set_word(d7, cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C9AE movem.l (a7)+,d0-d7/a0-a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[2] = rd32(m, save_sp + 40u);
    r->a[3] = rd32(m, save_sp + 44u);
    r->a[4] = rd32(m, save_sp + 48u);
    r->a[7] = sp + 4u;                              /* 0x08C9B2 rts */
    return 0;
}

int Pb_08C92A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint8_t flags;

    r->a[7] = save_sp;                              /* 0x08C92A movem.l d0-d1/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    /* 0x08C92E..0x08C942 lea.l $2edc(a5),a0 ; move.w #$6,-(a7) ; ... ; btst.l d0,(a0) */
    push_word(m, r, 0x0006u);
    r->a[7] += 2u;
    flags = rd8(m, a5 + 0x2EDCu);

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C944 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp;

    if ((flags & (1u << 6)) != 0u) {                /* 0x08C948 beq.b $8c94e */
        push_long(m, r, 0x0008C94Eu);               /* 0x08C94A jsr $8c98a(pc) */
        if (sub_08C98A(m, r) < 0) {
            return -1;
        }
    }

    r->a[7] += 4u;                                  /* 0x08C94E rts */
    return 0;
}
