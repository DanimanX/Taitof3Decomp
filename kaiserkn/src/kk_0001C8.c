/* ROM 0x0001C8: initialize the board after the RAM test, switch to user mode and run the main loop:
 * wait for VBlank, run one frame (0x00075A), and restart the game tasks when the service menu ends or
 * the start-up button is pressed.
 * Entries: 0x0001C8, 0x000234 (user stack handoff), 0x000252 (main loop), 0x000258 (waiting for VBlank),
 * 0x00027C (0x00075A returned). Exits: r->pc = 0x000238, 0x000252, or where the scheduler leaves. */
#include "kk_auto.h"
#include <stddef.h>

/* Captures from kaiserkn/work/tools
 * inj.py 0001C8 P_play2500 0004E4 N=1 MAXF=500 F3_EXIT=000238 F3_EXITPC=1 F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_FRAMEVAR=000100 F3_INJECT_REGS=A5=410000,A0=1C8,A2=400000,A4=400000,A6=1236,D0=1FFFC,D5=1FF00 F3_PORTS=1 F3_PAL=1 F3_EEPROM=1 F3_POKE8=413148=1C,413149=00 F3_EEP_POKEW=0=5441,1=4954,2=4F03,3=434D,4=384F,5=7001,6=3527,7=3000,8=0000,9=0201,A=FF89,B=0000,C=0000,D=0000,E=0000,F=C11A F3_INPUT=none
 */

/* ROM 0x00041A: initialize all four line tables per bank and the eight control blocks. */
static int init_line_ram(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x000488u;                         /* 0x00041A lea */
    r->a[1] = 0x624000u;                         /* 0x00041E movea.l */
    r->d[3] = 7u;                                /* 0x000424 moveq */
    r->d[0] = rd8(m, r->a[5] - 0x7EFAu) ? 2u : 0x3Eu; /* 0x000426..0x00042E */
    r->a[1] += r->d[0];                          /* 0x000430 adda.l */
    wr16(m, r->a[5] - 0x7EF8u, (uint16_t)r->d[0]); /* 0x000432 move.w */
    do {
        for (unsigned i = 0; i < 4; ++i) {
            r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); /* 0x000436/3A/3E/42 move.w */
            r->a[0] += 2u;
            push_long(m, r, 0x00043Au + 4u * i); /* 0x000438/3C/40/44 bsr */
            if (Kk_000478(m, r) < 0) return -1;
        }
        r->a[1] += 0x800u;                       /* 0x000446 lea */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u)); /* 0x00044A dbra */
    } while ((uint16_t)r->d[3] != 0xFFFFu);

    r->a[1] = 0x620000u;                         /* 0x00044E movea.l */
    r->d[3] = 7u;                                /* 0x000454 moveq */
    r->d[0] = set_word(r->d[0], 0x100Fu);        /* 0x000456 move.w */
    do {
        for (unsigned i = 0; i < 256; ++i) {     /* 0x00045A..0x000460 move.w / dbra */
            wr16(m, r->a[1], (uint16_t)r->d[0]);
            r->a[1] += 2u;
        }
        r->d[1] = set_word(r->d[1], 0xFFFFu);
        r->d[2] = (r->d[2] >> 4) | (r->d[2] << 28); /* 0x000464 ror.l */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x400u)); /* 0x000466 addi.w */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u)); /* 0x00046A dbra */
    } while ((uint16_t)r->d[3] != 0xFFFFu);
    wr16(m, 0x626000u, 0x800u);                  /* 0x00046E move.w */
    r->a[7] += 4u;                               /* 0x000476 rts */
    return 0;
}

int Kk_0001C8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    f3mem_t inputs = *m;

    switch (r->pc) {
    case 0x000238u: goto L_000238;
    case 0x000234u: goto L_000234;
    case 0x000252u: goto L_000252;
    case 0x000258u: goto L_000258;
    case 0x00027Cu: goto L_00027C;
    default: break;
    }

    push_long(m, r, 0x0001CEu);                 /* 0x0001C8 jsr $0011B6 */
    if (Kk_0011B6(m, r) < 0) return -1;
    r->a[0] = 0x00C00000u;                       /* 0x0001CE lea */
    r->d[1] = 0x800u;                            /* 0x0001D4 move.l */
    push_long(m, r, 0x0001E0u);                 /* 0x0001DA jsr $001FC4 */
    if (Kk_001FC4(m, r) < 0) return -1;
    wr16(m, 0x00C80000u, 0u);                    /* 0x0001E0 clr.w */
    push_long(m, r, 0x0001ECu);                 /* 0x0001E6 jsr $096C28 */
    if (Kk_096C28(m, r) < 0) return -1;
    push_long(m, r, 0x0001F2u);                 /* 0x0001EC jsr $00BFD4 */
    if (Kk_00BFD4(m, r) < 0) return -1;
    push_long(m, r, 0x0001F6u);                 /* 0x0001F2 jsr $000306 */
    if (Kk_000306(m, r) < 0) return -1;
    push_long(m, r, 0x0001FAu);                 /* 0x0001F6 jsr $000320 */
    if (Kk_000320(m, r) < 0) return -1;
    push_long(m, r, 0x0001FEu);                 /* 0x0001FA jsr $00041A */
    if (init_line_ram(m, r) < 0) return -1;
    push_long(m, r, 0x000202u);                 /* 0x0001FE jsr $000380 */
    if (Kk_000380(m, r) < 0) return -1;
    push_long(m, r, 0x000208u);                 /* 0x000202 jsr $0026BA */
    if (Kk_0026BA(m, r) < 0) return -1;
    push_long(m, r, 0x00020Cu);                 /* 0x000208 jsr $00032E */
    if (Kk_00032E(m, r) < 0) return -1;
    push_long(m, r, 0x000210u);                 /* 0x00020C jsr $000364 */
    if (Kk_000364(m, r) < 0) return -1;
    push_long(m, r, 0x000216u);                 /* 0x000210 jsr $007C76 */
    if (Kk_007C76(m, r) < 0) return -1;
    push_long(m, r, 0x00021Cu);                 /* 0x000216 jsr $09769E */
    if (Kk_09769E(m, r) < 0) return -1;
    push_long(m, r, 0x000222u);                 /* 0x00021C jsr $001372 */
    /* 0x0019AC reads the input bits 7..4 of the shared EEPROM port.
     * rd8 with a serial device attached only returns the DO bit. */
    inputs.eeprom = NULL;
    if (Kk_001372(&inputs, r) < 0) return -1; /* passes on the failure of a callee */
    push_long(m, r, 0x000228u);                 /* 0x000222 jsr $002756 */
    if (Kk_002756(m, r) < 0) return -1;
    push_long(m, r, 0x00022Eu);                 /* 0x000228 jsr $002BE0 */
    if (Kk_002BE0(m, r) < 0) return -1;
    push_long(m, r, 0x000234u);                 /* 0x00022E jsr $03D4CE */
    if (Kk_03D4CE(m, r) < 0) return -1;
    r->a[0] = a5 - 0x7F00u;                      /* 0x000234 lea */
    r->pc = 0x000238u;                           /* exit before move a0,usp */
    return 0;

L_000234:
    r->a[0] = a5 - 0x7F00u;                      /* 0x000234 lea -$7f00(a5),a0 */
L_000238:
    r->a[7] = r->a[0];                           /* 0x000238 move a0,usp ; 0x00023A move #0,sr: A7 is the user stack now */
    /* 0x00023E, 0x000240, 0x000242: nop */
    push_word(m, r, 0u);                         /* 0x000244 move.w #0,-(a7) */
    push_long(m, r, 0x00024Cu);                  /* 0x000248 jsr $c56.w: start task 0 */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 2u;                               /* 0x00024C addq.l #2,a7 */
    wr8(m, a5 - 0x7EF0u, 0u);                    /* 0x00024E clr.b -$7ef0(a5) */
    r->pc = 0x000252u;
    return 0;

L_000252:
    if (rd8(m, a5 - 0x7EF0u) == 0u) {            /* 0x000252 tst.b -$7ef0(a5) ; 0x000256 bne $26e */
L_000258:
        wr32(m, a5 - 0x7F00u, rd32(m, a5 - 0x7F00u) + 1u); /* 0x000258 addq.l #1,-$7f00(a5) */
        if (rd32(m, a5 - 0x7F00u) >= 0x000963D9u) { /* 0x00025C cmpi.l #$963d9 ; 0x000264 bcs $252 */
            /* No VBlank for 615385 turns. `reset` is privileged and this loop runs in user mode, so in the
             * game it takes the privilege-violation exception (vector 8, format 0 frame on the empty
             * supervisor stack); the jmp only runs if the CPU is in supervisor mode. */
            if ((r->sr & 0x2000u) == 0u) {       /* 0x000266 reset */
                uint32_t ssp = 0x417FFCu - 8u;
                wr16(m, ssp, (uint16_t)r->sr);
                wr32(m, ssp + 2u, 0x000266u);
                wr16(m, ssp + 6u, 0x0020u);
                r->a[7] = ssp;
                r->sr = (r->sr | 0x2000u) & 0x3FFFu;
                r->pc = rd32(m, 0x000020u);      /* handler 0x002174 */
                return 0;
            }
            r->pc = 0x0000F2u;                   /* 0x000268 jmp $f2.l (cold boot) */
            return 0;
        }
        r->pc = 0x000252u;
        return 0;
    }
    wr8(m, a5 - 0x7EF0u, 0u);                    /* 0x00026E clr.b -$7ef0(a5) */
    wr32(m, a5 - 0x7F00u, 0u);                   /* 0x000272 clr.l -$7f00(a5) */
    push_long(m, r, 0x00027Cu);                  /* 0x000276 jsr $75a.l */
    r->pc = 0x00075Au;
    return Kk_00075A(m, r);

L_00027C:
    if (rd8(m, a5 - 0x1E4Eu) != 0u) {            /* 0x00027C tst.b -$1e4e(a5) ; 0x000280 beq $292 */
        wr8(m, a5 - 0x1E4Eu, 0u);                /* 0x000282 clr.b -$1e4e(a5) */
        push_word(m, r, 0x01EEu);                /* 0x000286 move.w #$1ee,-(a7) */
        push_long(m, r, 0x000290u);              /* 0x00028A jsr $96d1a.l: sound */
        if (Kk_096D1A(m, r) < 0) return -1;
        r->a[7] += 2u;                           /* 0x000290 addq.l #2,a7 */
    }
    r->pc = 0x000252u;
    if (rd8(m, a5 + 0x13C8u) != 0u)              /* 0x000292 tst.b $13c8(a5) */
        return 0;                                /* 0x000296 bne $252 */
    if (rd8(m, a5 + 0x314Au) == 0u) {            /* 0x000298 tst.b $314a(a5) ; 0x00029C bne $2be */
        uint8_t now = (uint8_t)((int8_t)rd8(m, 0x4A0000u) >> 2); /* 0x00029E move.b $4a0000,d0 ; 0x0002A4 asr.b #2,d0 */
        uint8_t old;
        now &= rd8(m, 0x4A0001u);                /* 0x0002A6 and.b $4a0001,d0 */
        old = rd8(m, a5 - 0x7EF6u);              /* 0x0002AC move.b -$7ef6(a5),d1 */
        wr8(m, a5 - 0x7EF6u, now);               /* 0x0002B0 move.b d0,-$7ef6(a5) */
        old = (uint8_t)~old;                     /* 0x0002B4 not.b d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | old;
        now = (uint8_t)((now | old) & 2u);       /* 0x0002B6 or.b d1,d0 ; 0x0002B8 andi.b #2,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | now;
        if (now != 0u)                           /* 0x0002BC bne $252: bit 1 did not just go low */
            return 0;
    }
    /* drop every task and start the game again with task 1 */
    r->a[0] = a5 - 0x7E9Eu;                      /* 0x0002BE lea -$7e9e(a5),a0 */
    r->d[1] = 0x6000u;                           /* 0x0002C2 move.l #$6000,d1 */
    push_long(m, r, 0x0002CCu);                  /* 0x0002C8 jsr $1fc4.w */
    if (Kk_001FC4(m, r) < 0) return -1;
    wr8(m, a5 + 0x1398u, 0u);                    /* 0x0002CC sf.b $1398(a5) */
    wr8(m, a5 + 0x314Au, 0u);                    /* 0x0002D0 sf.b $314a(a5) */
    push_long(m, r, 0x0002DAu);                  /* 0x0002D4 jsr $2640.l */
    if (Kk_002640(m, r) < 0) return -1;
    push_long(m, r, 0x0002E0u);                  /* 0x0002DA jsr $26ba.l */
    if (Kk_0026BA(m, r) < 0) return -1;
    push_long(m, r, 0x0002E4u);                  /* 0x0002E0 jsr $32e(pc) */
    if (Kk_00032E(m, r) < 0) return -1;
    push_long(m, r, 0x0002E8u);                  /* 0x0002E4 jsr $41a(pc) */
    if (init_line_ram(m, r) < 0) return -1;
    wr16(m, a5 - 0x7EA8u, 0u);                   /* 0x0002E8 clr.w -$7ea8(a5) */
    wr16(m, a5 - 0x7EACu, 0u);                   /* 0x0002EC clr.w -$7eac(a5) */
    push_word(m, r, 1u);                         /* 0x0002F0 move.w #1,-(a7) */
    push_long(m, r, 0x0002F8u);                  /* 0x0002F4 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 2u;                               /* 0x0002F8 addq.l #2,a7 */
    r->pc = 0x000252u;                           /* 0x0002FA bra $252 */
    return 0;
}
