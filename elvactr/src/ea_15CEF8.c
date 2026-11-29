/* ROM 0x15CEF8: re-initialise the object at A4 for a fresh script run. It sets
 * bit 14 of the flag field at A4+0x5E, releases the sprite block at A4+4
 * through 0x0A6954, clears +4/+0x4E/+0x56/+0x44, points the script at
 * 0x15D45C (+0x1C) and the record cursor at A4+0x34 (+0x20), then tail-jumps
 * to 0x003A4A which installs the 0x3A9A/0x3AA0/0x3AA6/0x3AAC handler slots and
 * re-arms the object at 0x3A7A.
 *
 *   15CEF8  bfset $5e(a4){14:1} ; jsr $0A6954
 *   15CF04  move.l #0,$4(a4) ; move.w #0,$4e(a4) ; move.w #0,$56(a4)
 *   15CF18  move.l #$15D45C,$1c(a4) ; lea $34(a4),a0 ; move.l a0,$20(a4)
 *   15CF28  clr.w $44(a4) ; jmp $3A4A.l */
#include "ea_auto.h"

/* 0x0A6954: push the sprite block pointer at A4+4 onto the free list whose
 * head is A5-0xAE8, mark its byte +0x13 as free and clear A4+4. A1 = the
 * released block, A0 = the list slot it was linked into.
 *
 *   0A6954  d0 = $4(a4) ; beq $A6974 ; a1 = d0 ; a0 = (A5-0xAE8)
 *   0A6960  (a0)- = a1 ; A5-0xAE8 = a0 ; $13(a1) = 0 ; $4(a4) = 0 ; rts */
static void sub_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);                /* 0x0A6954 move.l $4(a4),d0 */
    uint32_t a0, a1;

    if (d0 == 0u) {                                   /* 0x0A6958 beq.b $A6974 */
        r->d[0] = 0u;
        r->a[7] += 4u;                                /* 0x0A6974 rts */
        return;
    }
    a1 = d0;                                          /* 0x0A695A movea.l d0,a1 */
    a0 = rd32(m, a5 - 0x0AE8u);                       /* 0x0A695C movea.l -$ae8(a5),a0 */
    a0 -= 4u;
    wr32(m, a0, a1);                                  /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a5 - 0x0AE8u, a0);                        /* 0x0A6962 move.l a0,-$ae8(a5) */
    wr8(m, a1 + 0x13u, 0u);                           /* 0x0A6966 move.b #$0,$13(a1) */
    wr32(m, a4 + 0x04u, 0u);                          /* 0x0A696C move.l #$0,$4(a4) */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                    /* 0x0A6974 rts */
}

int Ea_15CEF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x15CEF8 bfset $5e(a4){14:1}: memory bit fields count from the MSB of
     * the first byte, so bit 14 is mask 0x02 of the second byte. */
    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x02u));

    push_long(m, r, 0x15CF04u);                       /* 0x15CEFE jsr $0A6954 */
    sub_a6954(m, r);

    wr32(m, a4 + 0x04u, 0u);                          /* 0x15CF04 move.l #$0,$4(a4) */
    wr16(m, a4 + 0x4Eu, 0u);                          /* 0x15CF0C move.w #$0,$4e(a4) */
    wr16(m, a4 + 0x56u, 0u);                          /* 0x15CF12 move.w #$0,$56(a4) */
    wr32(m, a4 + 0x1Cu, 0x0015D45Cu);                 /* 0x15CF18 move.l #$15d45c,$1c(a4) */
    a0 = a4 + 0x34u;                                  /* 0x15CF20 lea $34(a4),a0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x20u, a0);                          /* 0x15CF24 move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                          /* 0x15CF28 clr.w $44(a4) */

    /* 0x15CF2C jmp $3A4A.l - install the handler slots and re-arm at 0x3A7A. */
    wr32(m, a4 + 0x0Cu, 0x00003A9Au);                 /* 0x003A4A move.l #$3a9a,$c(a4) */
    wr32(m, a4 + 0x10u, 0x00003AA0u);                 /* 0x003A52 move.l #$3aa0,$10(a4) */
    wr32(m, a4 + 0x14u, 0x00003AA6u);                 /* 0x003A5A move.l #$3aa6,$14(a4) */
    wr32(m, a4 + 0x18u, 0x00003AACu);                 /* 0x003A62 move.l #$3aac,$18(a4) */
    a0 = a4 + 0x34u;                                  /* 0x003A6A lea $34(a4),a0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x20u, a0);                          /* 0x003A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                            /* 0x003A72 lea $3A7A(pc),a6 */
    wr32(m, a4, 0x00003A7Au);                         /* 0x003A76 move.l a6,(a4) */

    r->a[7] += 4u;                                    /* 0x003A78 rts */
    return 0;
}
