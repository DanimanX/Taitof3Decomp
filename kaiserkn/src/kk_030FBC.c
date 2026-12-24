/* ROM 0x030FBC, 0x030FF6, 0x031B64, 0x0330DE: CPU fighter AI main loop (task body): reset SP to the saved task stack $122(A2), wait
 * while the fighter is busy (D7 bits 26/31/29 -> clr $58(A2), yield one frame via 0x02A8A2), then pick a branch from D6 (bit 12 ->
 * 0x03305E, bit 26 with $1A(A3) != 0 -> 0x0312BC), else choose the action with 0x03107A and jump through the 19 entries at 0x03100A.
 * 0x031B64 rolls one row of the action table A0 (rows of 16 weights and a handler). The handlers go on in one another and come back
 * here until one of them waits (0x000A86): Kk_030FBC follows them. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

/* a handler called a subroutine that does not set r->pc: run it and go back to the handler */
static int sub(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *))
{
    uint32_t pc = r->pc, ret = rd32(m, r->a[7]);

    if (fn(m, r) < 0) return -1;
    if (r->pc == pc) r->pc = ret;
    return 0;
}

static int own_part(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x030FCEu: goto L_030FCE;
    case 0x030FFCu: goto L_030FFC;          /* after its jsr $3107a, from the other handlers */
    case 0x030FF6u: goto L_030FF6;          /* entered by a branch from another fragment */
    case 0x031B64u: goto L_031B64;          /* entered by a branch from another fragment */
    case 0x0330DEu: goto L_0330DE;          /* entered by a branch from another fragment */
    default: break;
    }
    r->a[7] = rd32(m, r->a[2] + 0x122u);                             /* 0x030FBC movea.l $122(a2), a7 */
    goto L_030FCE;                                                   /* 0x030FC0 bra.w $30fce */
L_030FC4:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x030FC4 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x030FCEu);                           /* 0x030FC8 jsr $2a8a2.l */
L_030FCE:
    if ((r->d[7] & 0x4000000u) != 0u) goto L_030FC4;                 /* 0x030FCE btst.b #$1a, d7 ; 0x030FD2 bne.b $30fc4 */
    if ((r->d[7] & 0x80000000u) != 0u) goto L_030FC4;                /* 0x030FD4 btst.b #$1f, d7 ; 0x030FD8 bne.b $30fc4 */
    if ((r->d[7] & 0x20000000u) != 0u) goto L_030FC4;                /* 0x030FDA btst.b #$1d, d7 ; 0x030FDE bne.b $30fc4 */
    if ((r->d[6] & 0x1000u) != 0u) { r->pc = 0x03305Eu; return 0; }  /* 0x030FE0 btst.b #$c, d6 ; 0x030FE4 bne.w $3305e */
    if ((r->d[6] & 0x4000000u) == 0u) goto L_030FF6;                 /* 0x030FE8 btst.b #$1a, d6 ; 0x030FEC beq.b $30ff6 */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) { r->pc = 0x0312BCu; return 0; } /* 0x030FEE tst.w $1a(a3) ; 0x030FF2 bne.w $312bc */
L_030FF6:
    CALL(Kk_03107A, 0x03107Au, 0x030FFCu);                           /* 0x030FF6 jsr $3107a.l */
L_030FFC:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x138u));          /* 0x030FFC move.w $138(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x031000 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x031002 add.w d0, d0 */
    r->a[0] = rd32(m, 0x03100Au + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x031004 movea.l $3100a(pc, d0.w), a0 */
    r->pc = r->a[0];                                                 /* 0x031008 jmp (a0) */
    return 0;
L_031B64:
    wr32(m, r->a[2] + 0x134u, r->a[0]);                              /* 0x031B64 move.l a0, $134(a2) */
    CALL(s_001FF4, 0x001FF4u, 0x031B6Cu);                           /* 0x031B68 jsr $1ff4.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x031B6C andi.w #$ff, d0 */
    r->a[0] = rd32(m, r->a[2] + 0x134u);                             /* 0x031B70 movea.l $134(a2), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));         /* 0x031B74 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));  /* 0x031B78 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));           /* 0x031B7A andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));         /* 0x031B7E move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x031B82 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x031B84 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));      /* 0x031B86 add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x031B88 add.w d1, d1 */
L_031B8A:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1]))); /* 0x031B8A sub.w (a0, d1.w), d0 */
    if ((uint16_t)r->d[0] > 0xFFFFu - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1])) goto L_031B96; /* 0x031B8E bcs.b $31b96 */
    r->a[0] = r->a[0] + 0x24u;                                       /* 0x031B90 lea.l $24(a0), a0 */
    goto L_031B8A;                                                   /* 0x031B94 bra.b $31b8a */
L_031B96:
    r->a[0] = rd32(m, r->a[0] + 0x20u);                              /* 0x031B96 movea.l $20(a0), a0 */
    r->pc = r->a[0];                                                 /* 0x031B9A jmp (a0) */
    return 0;
L_0330DE:
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                  /* 0x0330DE move.b #$ff, $67(a2) */
    CALL(Kk_02AE04, 0x02AE04u, 0x0330EAu);                           /* 0x0330E4 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_0330F2;                      /* 0x0330EA beq.b $330f2 */
    CALL(Kk_02A770, 0x02A770u, 0x0330F2u);                           /* 0x0330EC jsr $2a770.l */
L_0330F2:
    r->a[0] = 0x0330FAu;                                             /* 0x0330F2 lea.l $330fa(pc), a0 */
    goto L_031B64;                                                   /* 0x0330F6 bra.w $31b64 */
}

int Kk_030FBC(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x031338u && own_part(m, r) < 0) return -1;         /* 0x031338 is only the rts of 0x031276 */
    for (;;) {
        switch (r->pc) {
        case 0x030FBCu: case 0x030FF6u: case 0x030FFCu: case 0x031B64u: case 0x0330DEu: if (own_part(m, r) < 0) return -1; break;
        case 0x031276u: if (sub(m, r, Kk_031276) < 0) return -1; break;
        case 0x031FACu: if (sub(m, r, Kk_031FAC) < 0) return -1; break;
        case 0x031FF4u: if (sub(m, r, Kk_031FF4) < 0) return -1; break;
        case 0x03268Cu: if (sub(m, r, Kk_03268C) < 0) return -1; break;
        case 0x0328D6u: if (sub(m, r, Kk_0328D6) < 0) return -1; break;
        case 0x0334D6u: if (sub(m, r, Kk_0334D6) < 0) return -1; break;
        case 0x02A7ACu: case 0x02A7B4u: case 0x02A7BCu: case 0x02A7C4u: case 0x02A7D6u: case 0x02A7DEu: case 0x02A7E6u: case 0x02A7EEu: if (Kk_02A7AC(m, r) < 0) return -1; break;
        case 0x02A804u: if (Kk_02A804(m, r) < 0) return -1; break;
        case 0x02A82Cu: case 0x02A834u: case 0x02A83Cu: case 0x02A85Cu: case 0x02A866u: case 0x02A86Cu: if (Kk_02A82C(m, r) < 0) return -1; break;
        case 0x02A8A2u: if (Kk_02A8A2(m, r) < 0) return -1; break;
        case 0x02A96Au: if (Kk_02A96A(m, r) < 0) return -1; break;
        case 0x02A9E0u: if (Kk_02A9E0(m, r) < 0) return -1; break;
        case 0x02AA22u: if (Kk_02AA22(m, r) < 0) return -1; break;
        case 0x02AA3Cu: if (Kk_02AA3C(m, r) < 0) return -1; break;
        case 0x02AB66u: if (Kk_02AB66(m, r) < 0) return -1; break;
        case 0x02AB9Au: if (Kk_02AB9A(m, r) < 0) return -1; break;
        case 0x02AC20u: if (Kk_02AC20(m, r) < 0) return -1; break;
        case 0x03128Cu: case 0x031338u: if (Kk_031276(m, r) < 0) return -1; break;
        case 0x0312BCu: case 0x0312D6u: case 0x0312E8u: case 0x03130Au: case 0x03130Eu: case 0x031320u: if (Kk_0312BC(m, r) < 0) return -1; break;
        case 0x03133Au: if (Kk_03133A(m, r) < 0) return -1; break;
        case 0x031476u: case 0x03161Au: case 0x03179Cu: case 0x03199Au: if (Kk_031476(m, r) < 0) return -1; break;
        case 0x031B9Cu: case 0x031BA6u: case 0x031BB0u: case 0x031BCAu: if (Kk_031B9C(m, r) < 0) return -1; break;
        case 0x031BCEu: case 0x031BE4u: case 0x031BE6u: case 0x031BF6u: if (Kk_031BCE(m, r) < 0) return -1; break;
        case 0x031C14u: if (Kk_031C14(m, r) < 0) return -1; break;
        case 0x031C26u: case 0x031C32u: case 0x031C40u: case 0x031C4Cu: case 0x031C5Cu: if (Kk_031C26(m, r) < 0) return -1; break;
        case 0x031C64u: case 0x031C70u: case 0x031CA6u: case 0x031CBCu: case 0x031CCAu: if (Kk_031C64(m, r) < 0) return -1; break;
        case 0x031CCEu: case 0x031CDAu: case 0x031CE8u: case 0x031CF4u: case 0x031D12u: case 0x031D2Au: case 0x031D32u: if (Kk_031CCE(m, r) < 0) return -1; break;
        case 0x031D36u: case 0x031D42u: if (Kk_031D36(m, r) < 0) return -1; break;
        case 0x031D50u: case 0x031D74u: if (Kk_031D50(m, r) < 0) return -1; break;
        case 0x031DACu: case 0x031DD0u: case 0x031DE8u: if (Kk_031DAC(m, r) < 0) return -1; break;
        case 0x032062u: if (Kk_032062(m, r) < 0) return -1; break;
        case 0x032230u: if (Kk_032230(m, r) < 0) return -1; break;
        case 0x032600u: case 0x03264Au: case 0x03287Eu: if (Kk_032600(m, r) < 0) return -1; break;
        case 0x032652u: case 0x032674u: case 0x032676u: if (Kk_032652(m, r) < 0) return -1; break;
        case 0x0326F2u: case 0x03271Eu: case 0x032728u: case 0x032752u: case 0x03275Cu: case 0x032776u: if (Kk_0326F2(m, r) < 0) return -1; break;
        case 0x0327A4u: if (Kk_0327A4(m, r) < 0) return -1; break;
        case 0x0327EAu: case 0x032808u: case 0x03282Eu: if (Kk_0327EA(m, r) < 0) return -1; break;
        case 0x03280Cu: case 0x03284Au: case 0x032854u: if (Kk_03280C(m, r) < 0) return -1; break;
        case 0x032880u: case 0x032890u: case 0x0328AEu: case 0x0328C4u: case 0x0328CEu: if (Kk_032880(m, r) < 0) return -1; break;
        case 0x0328E6u: case 0x032930u: case 0x032958u: if (Kk_0328E6(m, r) < 0) return -1; break;
        case 0x032AACu: case 0x032ABCu: case 0x032AE8u: case 0x032AECu: case 0x032AF8u: case 0x032B02u: case 0x032B2Au: case 0x032B46u: case 0x032B4Eu: if (Kk_032AAC(m, r) < 0) return -1; break;
        case 0x032C1Au: if (Kk_032C1A(m, r) < 0) return -1; break;
        case 0x032C3Au: case 0x032C5Au: case 0x032C80u: case 0x032C98u: case 0x032CBEu: if (Kk_032C3A(m, r) < 0) return -1; break;
        case 0x032CC2u: case 0x032CDEu: case 0x032D0Eu: case 0x032D36u: case 0x032D76u: case 0x032D94u: case 0x032DB2u: case 0x032DD2u: case 0x032E08u: case 0x032E16u: if (Kk_032CC2(m, r) < 0) return -1; break;
        case 0x032E1Au: case 0x032E4Cu: case 0x032E8Eu: case 0x032E9Cu: case 0x032EA6u: if (Kk_032E1A(m, r) < 0) return -1; break;
        case 0x032EB6u: case 0x032ECAu: if (Kk_032EB6(m, r) < 0) return -1; break;
        case 0x032EE2u: if (Kk_032EE2(m, r) < 0) return -1; break;
        case 0x03305Eu: case 0x03306Eu: case 0x033092u: case 0x0330A0u: case 0x0330C0u: case 0x0330CAu: case 0x0330D4u: if (Kk_03305E(m, r) < 0) return -1; break;
        case 0x03321Au: case 0x033252u: case 0x033268u: case 0x03327Eu: if (Kk_03321A(m, r) < 0) return -1; break;
        case 0x0332BCu: if (Kk_0332BC(m, r) < 0) return -1; break;
        case 0x033376u: case 0x033384u: case 0x033392u: case 0x0333A2u: case 0x0333C0u: case 0x0333ECu: if (Kk_033376(m, r) < 0) return -1; break;
        case 0x03342Cu: case 0x033442u: case 0x033450u: case 0x033472u: if (Kk_03342C(m, r) < 0) return -1; break;
        case 0x033486u: case 0x0334B2u: if (Kk_033486(m, r) < 0) return -1; break;
        case 0x0334B6u: case 0x0334CEu: if (Kk_0334B6(m, r) < 0) return -1; break;
        case 0x033504u: case 0x033520u: case 0x03352Au: case 0x033538u: case 0x03354Cu: case 0x033556u: case 0x033570u: if (Kk_033504(m, r) < 0) return -1; break;
        case 0x033574u: case 0x03358Au: if (Kk_033574(m, r) < 0) return -1; break;
        case 0x0335DEu: case 0x0335EAu: if (Kk_0335DE(m, r) < 0) return -1; break;
        case 0x0335F2u:
            if ((uint16_t)r->d[2] > 0x90u) { r->pc = 0x030FBCu; break; } /* 0x0335F2 cmpi.w #$90, d2 ; 0x0335F6 bhi.w $30fbc */
            /* fall through */
        case 0x033604u: case 0x033626u: case 0x03364Cu: case 0x03365Au: if (Kk_0335F2(m, r) < 0) return -1; break;
        case 0x033662u: case 0x033686u: case 0x033692u: if (Kk_033662(m, r) < 0) return -1; break;
        case 0x0336B6u: case 0x033722u: case 0x033736u: case 0x033754u: if (Kk_033722(m, r) < 0) return -1; break;
        case 0x0336D0u: if (Kk_0336D0(m, r) < 0) return -1; break;
        case 0x0336E4u: case 0x0336EEu: case 0x0336F8u: case 0x03370Cu: case 0x033716u: if (Kk_0336E4(m, r) < 0) return -1; break;
        case 0x03375Cu: case 0x03376Eu: if (Kk_03375C(m, r) < 0) return -1; break;
        case 0x033776u: if (Kk_033776(m, r) < 0) return -1; break;
        default: return 0;                                           /* the yield, or a jump out of these handlers */
        }
    }
}
