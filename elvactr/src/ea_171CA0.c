/* ROM 0x171CA0: test a mask argument against a byte selected by the caller --
 * byte = *(A0) & (int16)arg2; on zero it calls Ea_0069F4 with (mask arg3 = 3,
 * dst arg4, string 0x17482D), otherwise with (4, dst, string 0x174831).
 *
 *   171CA0  link.w   a6,#$0
 *   171CA4  movea.l  $8(a6),a0        ; A0 = word* arg1
 *   171CA8  moveq    #$0,d0
 *   171CAA  move.b   (a0),d0          ; D0 = zero-extended byte
 *   171CAC  move.w   $10(a6),d1
 *   171CB0  ext.l    d1               ; D1 = sign-extended 16-bit mask
 *   171CB2  and.l    d1,d0
 *   171CB4  bne.b    $171cc6
 *   171CB6  move.w   #$3,-(a7)        ; ---- taken when the test is zero
 *   171CBA  move.l   $c(a6),-(a7)
 *   171CBE  pea.l    $17482d.l
 *   171CC4  bra.b    $171cd4
 *   171CC6  move.w   #$4,-(a7)        ; ---- taken when the test is non-zero
 *   171CCA  move.l   $c(a6),-(a7)
 *   171CCE  pea.l    $174831.l
 *   171CD4  jsr      $69f4.l
 *   171CDA  lea.l    $a(a7),a7
 *   171CDE  unlk     a6
 *   171CE0  rts
 *
 * D0 gets the callee's result, D1 keeps the sign-extended mask; A0 is whatever
 * the callee leaves. Nothing else changes state. */
#include "ea_auto.h"

int Ea_171CA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[7] - 4u;
    const uint32_t a6_in = r->a[6];
    uint32_t src;
    uint32_t byte;
    uint16_t word;
    int zero;

    wr32(m, frame, r->a[6]);                       /* 0x171CA0 link.w A6,#0 */
    r->a[6] = frame;

    r->a[0] = rd32(m, frame + 8u);                 /* 0x171CA4 movea.l $8(a6),A0 */
    r->d[0] = (uint32_t)(uint8_t)rd8(m, r->a[0]);  /* 0x171CA8 .. 0x171CAA */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, frame + 0x10u); /* 0x171CAC ext.l */
    r->d[0] = r->d[0] & r->d[1];                   /* 0x171CB2 and.l D1,D0 */
    zero = (r->d[0] == 0u);                        /* 0x171CB4 bne */

    /* 0x171CB6/0x171CC6: pick the two stack arguments for the callee. */
    word = zero ? 3u : 4u;
    src = zero ? 0x17482Du : 0x174831u;
    byte = rd32(m, frame + 0xCu);                  /* 0x171CBA/0x171CCA $c(a6) */

    push_word(m, r, word);                         /* 0x171CB6 / 0x171CC6 */
    push_long(m, r, byte);                         /* 0x171CBA / 0x171CCA */
    push_long(m, r, src);                          /* 0x171CBE / 0x171CCE */
    push_long(m, r, 0x171CDAu);                    /* return PC for jsr $69f4 */
    Ea_0069F4(m, r);                               /* 0x171CD4 jsr $69f4 */

    r->a[7] += 0xAu;                               /* 0x171CDA lea.l $a(a7),a7 */
    /* 0x171CDE unlk a6: the saved A6 comes back. Taken from the entry value, not
     * re-read: the capture harness passes a destination inside the ROM image,
     * where the copy lands on the test stack instead of being dropped. */
    r->a[6] = a6_in;
    r->a[7] = frame + 8u;                          /* 0x171CE0 rts pops the caller PC */
    return 0;
}
