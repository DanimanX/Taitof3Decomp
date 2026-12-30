/* ROM 0x0007EE: print RAM-test error labels (ADDRESS, WRITE DATA, READ) and hex values (A0, D1, D2) to 0x61Cxxx, then halt at 0x000866. */
#include "pb_auto.h"

/* Helper 0x00086C: copy NUL-terminated ASCII string from A3 into word-wide text VRAM at A4, returning via jmp (A6). */
static void put_str_00086C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d5;

    for (;;) {                                      /* 0x00086C..0x000876 */
        uint8_t ch = rd8(m, a3);                    /* 0x00086E move.b (a3)+, d5 */
        a3 += 1u;
        d5 = (uint32_t)ch;                          /* 0x00086C clr.l d5 */
        if (ch == 0u) {                             /* 0x000870 beq.w $878 */
            break;
        }
        wr16(m, a4, (uint16_t)d5);                  /* 0x000874 move.w d5, (a4)+ */
        a4 += 2u;
    }

    r->d[5] = d5;
    r->a[3] = a3;
    r->a[4] = a4;
    r->pc = r->a[6];                                /* 0x000878 jmp (a6) */
}

/* Helper 0x00087A: write 8 hex digits of D5 into word-wide text VRAM at A4 using 0x000890 table, returning via jmp (A6). */
static void put_hex_00087A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t a4 = r->a[4];
    uint16_t d7 = 7u;                               /* 0x00087A moveq #$7, d7 */
    uint16_t cnt;

    do {                                            /* 0x00087C..0x00088A */
        uint8_t ch;
        d5 = (d5 << 4) | (d5 >> 28);                /* 0x00087C rol.l #$4, d5 */
        d6 = set_word(d6, (uint16_t)(d5 & 0x000Fu)); /* 0x00087E..0x000880 move.w d5, d6 ; andi.w #$f, d6 */
        ch = rd8(m, 0x00000890u + (d6 & 0x000Fu));  /* 0x000884 move.b $890(pc, d6.w), d6 */
        d6 = (d6 & 0xFFFFFF00u) | ch;
        wr16(m, a4, (uint16_t)d6);                  /* 0x000888 move.w d6, (a4)+ */
        a4 += 2u;
        cnt = d7--;
    } while (cnt != 0u);                            /* 0x00088A dbra d7, $87c */

    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = set_word(0u, d7);                     /* 0x00087A moveq #$7, d7 -> dbra ends at 0xFFFF */
    r->a[4] = a4;
    r->pc = r->a[6];                                /* 0x00088E jmp (a6) */
}

int Pb_0007EE(const f3mem_t *m, f3regs_t *r)
{
    r->a[3] = 0x000009F9u;                          /* 0x0007EE movea.l #$9f9, a3 */
    r->a[4] = 0x0061C414u;                          /* 0x0007F4 lea.l $61c414.l, a4 */
    r->a[6] = 0x00000804u;                          /* 0x0007FA lea.l $804(pc), a6 */
    put_str_00086C(m, r);                           /* 0x0007FE jmp $86c.l */

    r->a[3] = 0x00000A0Fu;                          /* 0x000804 movea.l #$a0f, a3 */
    r->a[4] = 0x0061C514u;                          /* 0x00080A lea.l $61c514.l, a4 */
    r->a[6] = 0x0000081Au;                          /* 0x000810 lea.l $81a(pc), a6 */
    put_str_00086C(m, r);                           /* 0x000814 jmp $86c.l */

    r->a[3] = 0x00000A25u;                          /* 0x00081A movea.l #$a25, a3 */
    r->a[4] = 0x0061C614u;                          /* 0x000820 lea.l $61c614.l, a4 */
    r->a[6] = 0x00000830u;                          /* 0x000826 lea.l $830(pc), a6 */
    put_str_00086C(m, r);                           /* 0x00082A jmp $86c.l */

    r->d[5] = r->a[0];                              /* 0x000830 move.l a0, d5 */
    r->a[4] = 0x0061C42Cu;                          /* 0x000832 lea.l $61c42c.l, a4 */
    r->a[6] = 0x00000842u;                          /* 0x000838 lea.l $842(pc), a6 */
    put_hex_00087A(m, r);                           /* 0x00083C jmp $87a.l */

    r->d[5] = r->d[1];                              /* 0x000842 move.l d1, d5 */
    r->a[4] = 0x0061C52Cu;                          /* 0x000844 lea.l $61c52c.l, a4 */
    r->a[6] = 0x00000854u;                          /* 0x00084A lea.l $854(pc), a6 */
    put_hex_00087A(m, r);                           /* 0x00084E jmp $87a.l */

    r->d[5] = r->d[2];                              /* 0x000854 move.l d2, d5 */
    r->a[4] = 0x0061C62Cu;                          /* 0x000856 lea.l $61c62c.l, a4 */
    r->a[6] = 0x00000866u;                          /* 0x00085C lea.l $866(pc), a6 */
    put_hex_00087A(m, r);                           /* 0x000860 jmp $87a.l */

    /* Capture stops at 0x000866 (jmp $866.l halt loop), SP stays at entry_SP. */
    return 0;
}
