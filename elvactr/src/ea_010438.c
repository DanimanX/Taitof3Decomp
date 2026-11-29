/* ROM 0x010438: wait-screen ("WAIT A MOMENT") task entry — it re-copies the
 * 0x2000-byte sprite blob ROM 0x10F5C -> gfx RAM 0x61E000, validates the
 * backup-RAM record at 0x4001F0 through 0x006670, and on the intact arm seeds
 * the ten 12-byte high-score records at 0x40CE3A from the ROM templates, draws
 * the 13-character banner at 0x61C79C, queues two sound ids and sleeps on
 * TRAP #4 before spawning the ranking tasks (0x106F8, 0x5100, later 0xA4EE0)
 * and falling into the per-frame service loop at 0x104F0:
 *
 *   010438  jsr $6DC2         ; ROM 0x10F5C -> 0x61E000, 0x800 swap longs
 *   01043E  jsr $6670         ; backup-RAM check, d0 = 0 when intact
 *   010444  tst.l d0 ; bne.w $10696        (changed record -> 0x10696 reset)
 *   01044A  trap #5           ; kernel yield
 *   01044C  jsr $16FE4C       ; high-score defaults + clear 0x40CE30/0x40CE38
 *   010452  move.w #$8,-(SP) ; pea $61C79C ; pea $106E8(pc) ; jsr $69F4
 *   010468  lea $a(SP),SP     ; the banner text "WAIT A MOMENT" at 0x106E8
 *   01046C  move.l #$B4,-(SP) ; trap #4   (sleep 0xB4 ticks)
 *   010474  addq.l #4,SP ; jsr $2F3A with sound id 0 ; jsr $2F3A with 0x1DC
 *   010492  move.l #$B4,-(SP) ; trap #4
 *   01049A  jsr $2F3A with 0x1DD ; movec d0,cacr ; jsr $32A4(A5-0x7F2C x4)
 *   0104C4  task create 0x106F8 (id 0xF), 0x5100 (id 0xE)
 *   0104E4  jsr $6DC2 ; jsr $0A4F16 (checks ROM word 0x1FFFFE == 1/2)
 *   0104F0  jsr $6DC2 ; trap #5 ; clr.l A5-0x7854 ; jsr $4E38 ; jsr $132724
 *   010506  jsr $6D96 ; task create 0xA4EE0 ; A5-0x7EB0 = A5-0x7F31
 *   010522  trap #5 ; bsr $105AE (0x10684 + 0x105B8 debug print) ... service
 *           loop, 0x10550 ends the stage (trap #2 wake 0x3FFE + 0x3200 +
 *           sound/bgm stop), 0x105AA bra $104F0 re-arms the whole block.
 *
 * Why the capture is short: 0x10438 is a boot-time task body (spawned once at
 * cold start from 0x1398, never again in gameplay), and every one of its
 * TRAP #4 sleeps and TRAP #5 yields hands the CPU to the other tasks, so a
 * capture cannot span one of them without dragging the whole frame's task
 * activity into the pair. The verified span here is therefore
 * 0x010438..0x010472: the sprite copy, the backup-RAM check and its branch,
 * the high-score defaults and the banner text. The capture's "pre" is taken at
 * 0x01044C (right after the first yield, whose context switch is kernel-owned
 * and register-transparent) while the injected call itself starts at
 * 0x010438, so 0x006DC2's copy and 0x006670's result are inside the pair.
 * Everything from 0x010474 on is listed above but NOT translated: no capture
 * can reach it in one frame (each chunk is fenced by a 0xB4-tick TRAP #4).
 *
 *   01044A  trap #5: yield; execution continues at 0x01044C (kernel-owned).  */
#include "ea_auto.h"

int Ea_010438(const f3mem_t *m, f3regs_t *r)
{
    int rec;

    /* 0x010438 jsr $6dc2.l — swap-copy 0x800 longs ROM 0x10F5C -> 0x61E000. */
    push_long(m, r, 0x0001043Eu);
    Ea_006DC2(m, r);

    /* 0x01043E jsr $6670.l — validate the 0x4001F0 record; d0 = 0 when every
     * tag/checksum word still matches the ROM defaults. */
    push_long(m, r, 0x00010444u);
    rec = Ea_006670(m, r);
    if (rec < 0)
        return -1;                                 /* 0x6670's rebuild path (0x6786..) */

    /* 0x010444 tst.l d0 ; 0x010446 bne.w $10696 — a changed record takes the
     * 0x10696 arm (jsr $D38, TRAP #2 wake 0x7FFE, spawn 0x1742D8, clear
     * A5-0x7F33/0x7F38/0x7EB0 and the 0x106E2 yield loop). That arm needs
     * 0x000B58/0x003200 and the kernel TRAP #2, and 0x006670 only returns
     * "changed" after its multi-frame screen rebuild, so no capture reaches
     * it; 0x006670 already reports it as untranslated above. */
    if (r->d[0] != 0u)
        return -1;

    /* 0x01044C jsr $16fe4c.l — ten 12-byte high-score records
     * 0x40CE3A..0x40CEB2 from the ROM templates at 0x16FE84 (score.l, name.l,
     * word 0x0001 at +4, 0xFFFF at +6) and the two counters 0x40CE30/0x40CE38
     * cleared. */
    push_long(m, r, 0x00010452u);
    Ea_16FE4C(m, r);

    /* 0x010452 move.w #$8,-(a7) ; 0x010456 pea.l $61c79c ; 0x01045C pea.l
     * $106e8(pc) ; 0x010462 jsr $69f4 — draw the 13-char banner "WAIT A
     * MOMENT" (0x106E8) to 0x61C79C with attribute byte 8; 0x69F4 leaves
     * D0 = the destination cursor (0x61C79C + 2*13 = 0x61C7B6). */
    push_word(m, r, 0x0008u);
    push_long(m, r, 0x0061C79Cu);
    push_long(m, r, 0x000106E8u);
    push_long(m, r, 0x00010468u);
    Ea_0069F4(m, r);
    r->a[7] += 10u;

    /* 0x01046C move.l #$b4,-(a7) ; 0x010472 trap #4 — hand the 0xB4-tick sleep
     * argument to the kernel, which saves the task context and reschedules.
     * The capture ends at this TRAP; the resumption at 0x010474 is not
     * translated (see the header). */
    push_long(m, r, 0x000000B4u);
    return 0;
}
