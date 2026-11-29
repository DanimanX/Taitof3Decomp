/* ROM 0x0040B2: run one script command of an object: take the handler pointer
 * from the script cursor A3 (A0 = *(A3), A3 += 4), stow the advanced cursor in
 * A4+0x1C, call that handler, reload the cursor from A4+0x1C and fall into the
 * shared epilogue at 0x41FE, which stows the cursor again and, when flag bit 13
 * of the flags word at A4+0x5E is set, adds the signed word A4+0x44 to A4+0xB6.
 *
 *   0040B2  movea.l (A3)+,A0        ; handler pointer, cursor advanced
 *   0040B4  move.l  A3,$1C(A4)      ; save cursor into the object
 *   0040B8  jsr     (A0)            ; run the handler (it pops its return address)
 *   0040BA  movea.l $1C(A4),A3      ; handler may have moved the cursor on
 *   0040BE  bra.w   $41FE           ; epilogue
 *   0041FE  move.l  A3,$1C(A4)
 *   004202  bftst   $5E(A4){13:1}   ; bit 13 of the first byte pair: 0x04 in byte 0x5F
 *   004208  beq.b   $4214
 *   00420A  move.w  $44(A4),D0
 *   00420E  ble.b   $4214           ; signed: only a positive bias applies
 *   004210  add.w   D0,$B6(A4)
 *   004214  rts
 *
 * The jsr target comes from the script data, so it is dispatched on the
 * pointer value: the two handlers reached in the capture are the already
 * translated routines Ea_0A8238 / Ea_0A813A; any other target is reported
 * undecompiled (-1). */
#include "ea_auto.h"

int Ea_0040B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a3, a0;
    int16_t w;

    /* 0x0040B2 movea.l (A3)+,A0 ; 0x0040B4 move.l A3,$1C(A4) */
    a3 = r->a[3];
    a0 = rd32(m, a3);
    a3 += 4u;
    r->a[3] = a3;
    r->a[0] = a0;
    wr32(m, a4 + 0x1Cu, a3);

    /* 0x0040B8 jsr (A0): script command handler */
    push_long(m, r, 0x0040BAu);
    switch (a0) {
    case 0x000A8238uL:
        Ea_0A8238(m, r);                               /* pops the 0x0040BA frame */
        break;
    case 0x000A813AuL:
        Ea_0A813A(m, r);
        break;
    default:
        return -1;                                     /* handler not translated */
    }
    r->a[7] = sp;                                      /* callee's rts popped it */

    /* 0x0040BA movea.l $1C(A4),A3 ; 0x0040BE bra.w 0x0041FE */
    a3 = rd32(m, a4 + 0x1Cu);
    r->a[3] = a3;

    /* 0x0041FE move.l A3,$1C(A4) */
    wr32(m, a4 + 0x1Cu, a3);

    /* 0x004202 bftst $5E(A4){13:1} ; 0x004208 beq.b 0x004214 */
    if ((rd8(m, a4 + 0x5Fu) & 0x04u) != 0u) {
        /* 0x00420A move.w $44(A4),D0 ; 0x00420E ble.b 0x004214 */
        w = (int16_t)rd16(m, a4 + 0x44u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)(uint16_t)w;
        if (w > 0) {
            /* 0x004210 add.w D0,$B6(A4) */
            wr16(m, a4 + 0xB6u, (uint16_t)(rd16(m, a4 + 0xB6u) + (uint16_t)w));
        }
    }

    r->a[7] = sp + 4u;                                 /* 0x004214 rts */
    return 0;
}
