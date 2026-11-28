/* ROM 0x136AA8: queue the ROM sound-record chain selected by the word at
 * A5-0x6104 into the 0x30-slot DPRAM command list at 0x416000. The chain
 * pointer comes from the 8-entry long table at 0x136AFA; each positive long is
 * queued as a 0x20-byte transfer with the count word (0x3B80, 0x3B00, ...),
 * a zero long just burns one count step and a negative long terminates.
 * Every register is preserved. */
#include "ea_auto.h"

/* 0x000C58: append one (length, address, value) command to the queue at
 * 0x416000 (8 bytes per slot, 0x30 slots, word count at 0x417240). Returns
 * D0 = 0, or D0 = -1 when the queue is full. Runs with interrupts masked. */
static int s_000c58(const f3mem_t *m, uint32_t addr, uint32_t value, uint16_t len)
{
    uint16_t n, d2;

    /* 0x000C70 move.w $417240.l,d2 ; 0x000C76 cmpi.w #$30,d2 ; 0x000C7A bge */
    n = rd16(m, 0x00417240u);
    d2 = n;
    if ((int16_t)d2 >= 0x30)
        return -1;                                       /* 0x000CAC moveq #$ff,d0 */
    d2 = (uint16_t)(d2 << 3);                            /* 0x000C7C lsl.w #$3,d2 */
    {
        uint32_t a2 = 0x00416000u + (uint32_t)(int32_t)(int16_t)d2; /* 0x000C7E/0x000C84 */

        wr16(m, a2 + 0u, len);                           /* 0x000C86 move.w d1,(a2) */
        wr32(m, a2 + 2u, addr);                          /* 0x000C88 move.l a0,$2(a2) */
        wr16(m, a2 + 6u, (uint16_t)value);               /* 0x000C8C move.w d0,$6(a2) */
    }
    wr16(m, 0x00417242u, 2u);                            /* 0x000C90 move.w #$2,$417242.l */
    wr16(m, 0x00417240u, (uint16_t)(n + 1u));            /* 0x000C98 addq.w #$1,$417240.l */
    return 0;                                            /* 0x000C9E moveq #$0,d0 */
}

int Ea_136AA8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1, a0;
    uint16_t d2 = 0x3B80u;

    /* 0x136AB0 move.w -$6104(a5),d0 ; 0x136AB4 bpl.b $136ab8 ; 0x136AB6 clr.l d0 */
    d0 = (uint16_t)rd16(m, a5 - 0x6104u);
    if ((int16_t)(uint16_t)d0 >= 0)
        d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    else
        d0 = 0u;

    /* 0x136AB8 lea.l $136afa(pc),a0 ; 0x136ABC movea.l (a0,d0.w*4),a0 */
    a0 = rd32(m, 0x136AFAu + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0);

    for (;;) {
        /* 0x136AC4 move.l (a0)+,d1 ; 0x136AC6 beq.w $136aec ; 0x136ACA bmi.w $136af2 */
        d1 = rd32(m, a0);
        a0 += 4u;
        if (d1 == 0u)
            goto step;                                   /* 0x136AEC */
        if ((int32_t)d1 < 0)
            break;                                       /* 0x136AF2 */

        /* 0x136ACE..0x136AD8 jsr $c58.l with args (d1, d2, 0x20) */
        if (s_000c58(m, d1, d2, 0x20u) < 0) {
            /* 0x136AE8 trap #5: the queue is full, a path the ROM aborts on */
            return -1;
        }
step:
        d2 = (uint16_t)(d2 - 0x0080u);                   /* 0x136AEC subi.w #$80,d2 */
        /* 0x136AF0 bra.b $136ac4 */
    }

    /* 0x136AF2 movem.l (a7)+,d0-d2/a0-a1 ; unlk a6 ; 0x136AF8 rts -- all
     * registers come back as they went in. */
    r->a[7] = sp + 4u;
    return 0;
}
