/* ROM 0x15033C: per-frame velocity step. Reads the object flags byte at
 * 0x10(A0), looks up a long value in the ROM table at 0x783C indexed by
 * word 0x5A(A4)-0x101, doubles it for a "reverse" direction (callee 0x15039A
 * returns -1) and again for flag bit 7, then adds it to the long at 0x62(A1)
 * (0x62(A5-0x842) normally, 0x62(A5+0x9A) when object flag bit 3 is set).
 *
 *   15033C  movem.l {D0 A1},-(SP)
 *   150340  A0 = (A4+$4)                          ; object pointer
 *   150344  A1 = A5-$842
 *   150348  btst #5,$10(A0) ; bne 150394          ; skip everything
 *   150350  btst #3,$10(A0) ; beq 15035C
 *   150358  A1 = A5+$9A
 *   15035C  A0 = $783C                            ; long table base (ROM)
 *   150362  D0 = 0 ; D0.w = (A4+$5A) ; subi.w #$101,D0
 *   15036C  D1 = (A0, D0.w*4)                     ; sign-extended D0.w, scale 4
 *   150370  D0.w = (A4+$4A)
 *   150374  push A0 ; bsr 15039A ; pop A0          ; callee leaves D0 in {0,-1}
 *   150380  beq 150386                             ; Z from the callee's moveq
 *   150384  asl.l #1,D1
 *   150386  btst #7,$10(A0) ; beq 150390
 *   15038E  asl.l #1,D1
 *   150390  add.l D1,(A1+$62)
 *   150394  movem.l (SP)+,{D0 A1} ; rts
 *
 * D0 and A1 are restored; D1 and A0 keep the values computed above. */
#include "ea_auto.h"

int Ea_15033C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t w;

    /* 0x15033C movem.l {D0 A1},-(SP) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    /* 0x150340 movea.l $4(A4),A0 ; 0x150344 lea -$842(A5),A1 */
    r->a[0] = rd32(m, a4 + 0x0004u);
    r->a[1] = a5 - 0x0842u;

    /* 0x150348 btst.b #5,$10(A0) ; bne.b 0x150394 */
    if (!((rd8(m, r->a[0] + 0x0010u) >> 5) & 1u)) {
        /* 0x150350 btst.b #3,$10(A0) ; beq.b 0x15035C */
        if ((rd8(m, r->a[0] + 0x0010u) >> 3) & 1u)
            r->a[1] = a5 + 0x009Au;                 /* 0x150358 lea $9A(A5),A1 */

        /* 0x15035C lea $0000783C.l,A0 */
        r->a[0] = 0x0000783Cu;

        /* 0x150362 moveq #0,D0 ; 0x150364 move.w $5A(A4),D0 ; subi.w #$101,D0 */
        w = rd16(m, a4 + 0x005Au);
        r->d[0] = (uint32_t)(uint16_t)(w - 0x0101u);

        /* 0x15036C move.l (A0,D0.w*4),D1  (D0.w sign-extended, scale 4) */
        r->d[1] = rd32(m, 0x0000783Cu +
                          (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4));

        /* 0x150370 move.w $4A(A4),D0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x004Au);

        /* 0x150374 movem.l A0,-(SP) */
        r->a[7] -= 4u;
        wr32(m, r->a[7], r->a[0]);
        /* 0x150378 bsr.w 0x15039A */
        push_long(m, r, 0x00015037Cu);
        Ea_15039A(m, r);
        /* 0x15037C movem.l (SP)+,A0 */
        r->a[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;

        /* 0x150380 beq.w 0x150386 -- Z comes from the callee's final moveq
         * ($1503BE moveq #-1,D0 / $1503C2 moveq #0,D0) */
        if (r->d[0] != 0u)
            r->d[1] <<= 1;                          /* 0x150384 asl.l #1,D1 */

        /* 0x150386 btst.b #7,$10(A0) ; beq.b 0x150390 */
        if ((rd8(m, r->a[0] + 0x0010u) >> 7) & 1u)
            r->d[1] <<= 1;                          /* 0x15038E asl.l #1,D1 */

        /* 0x150390 add.l D1,$62(A1) */
        wr32(m, r->a[1] + 0x0062u,
             rd32(m, r->a[1] + 0x0062u) + r->d[1]);
    }

    /* 0x150394 movem.l (SP)+,{D0 A1} ; rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    return 0;
}
