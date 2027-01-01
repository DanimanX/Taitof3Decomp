/* ROM 0x08D282: draw region-2 continue prompt if ROM word 0x1FFFFE == 2, else restore regs and return. */
#include "pb_auto.h"

int Pb_08D282(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 52u;

    r->a[7] = save_sp;                              /* 0x08D282 movem.l d0-d7/a0-a4, -(a7) */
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

    if (rd16(m, 0x001FFFFEu) == 2u) {               /* 0x08D286..0x08D28E cmpi.w #$2, $1ffffe.l ; bne.w $8d2ce */
        /* 0x08D292..0x08D2CA (no capture reaches it yet, not counted; 0x1FFFFE is ROM word 0x0003) */
        r->a[0] = 0x0008D4B5u;                      /* 0x08D292 lea.l $8d4b5.l, a0 */
        r->d[0] = set_word(r->d[0], 0x003Cu);       /* 0x08D298 move.w #$3c, d0 */
        r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x2F9Cu)); /* 0x08D29C move.w $2f9c(a5), d1 */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0028u)); /* 0x08D2A0 addi.w #$28, d1 */
        r->d[2] = set_word(r->d[2], 0x0126u);       /* 0x08D2A4 move.w #$126, d2 */
        push_long(m, r, 0x0008D2AEu);               /* 0x08D2A8 jsr $8a8a8.l */
        if (Pb_08A8A8(m, r) < 0) {
            return -1;
        }

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x0470u); /* 0x08D2AE move.b -$470(a5), d0 */
        push_long(m, r, r->d[0]);                   /* 0x08D2B2 move.l d0, -(a7) */
        push_long(m, r, 0x0008D2B8u);               /* 0x08D2B4 bsr.w $8d2d4 */
        if (Pb_08D2D4(m, r) < 0) {
            return -1;
        }

        r->d[0] = rd32(m, r->a[7]);                 /* 0x08D2B8 move.l (a7)+, d0 */
        r->a[7] += 4u;
        if ((uint8_t)r->d[0] != rd8(m, r->a[5] - 0x0470u)) { /* 0x08D2BA..0x08D2BE cmp.b -$470(a5), d0 ; beq.b $8d2ce */
            push_word(m, r, 0x0018u);               /* 0x08D2C0 move.w #$18, -(a7) */
            push_long(m, r, 0x0008D2CAu);           /* 0x08D2C4 jsr $3c72.l */
            if (Pb_003C72(m, r) < 0) {
                return -1;
            }
            r->a[7] += 2u;                          /* 0x08D2CA lea.l $2(a7), a7 */
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08D2CE movem.l (a7)+, d0-d7/a0-a4 */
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
    r->a[7] = sp + 4u;                              /* 0x08D2D2 rts */
    return 0;
}
