/* ROM 0x018718: Run the stage scroll sequences and game-over transition, one scheduler segment at a time. */
#include "gl_auto.h"

/* Each yield saves its continuation on the emulated stack. The scheduler
 * supplies the exit PC, which can belong to a different task. */
static int update_layers(const f3mem_t *m, f3regs_t *r);
static int finish_task(const f3mem_t *m, f3regs_t *r);
static int sub_001D58(const f3mem_t *m, f3regs_t *r);
static int sub_002922(const f3mem_t *m, f3regs_t *r);
static int sub_00DD66(const f3mem_t *m, f3regs_t *r);
static int sub_01310A(const f3mem_t *m, f3regs_t *r);
static int run_layer(const f3mem_t *m, f3regs_t *r, uint32_t fn);
static int clear_strip(const f3mem_t *m, f3regs_t *r, int resume);
static int load_strips(const f3mem_t *m, f3regs_t *r, int resume);
static int sub_005A6E(const f3mem_t *m, f3regs_t *r);
static int sub_018B34(const f3mem_t *m, f3regs_t *r);
static int sub_018B72(const f3mem_t *m, f3regs_t *r);
static int sub_018CE2(const f3mem_t *m, f3regs_t *r);
static int sub_018D26(const f3mem_t *m, f3regs_t *r);
static int sub_018D72(const f3mem_t *m, f3regs_t *r);
static int sub_018DB0(const f3mem_t *m, f3regs_t *r);
static int sub_018DF4(const f3mem_t *m, f3regs_t *r);
static int sub_018E90(const f3mem_t *m, f3regs_t *r);
static int sub_018ECE(const f3mem_t *m, f3regs_t *r);
static int sub_018F1C(const f3mem_t *m, f3regs_t *r);
static int sub_018FDC(const f3mem_t *m, f3regs_t *r);
static int sub_018FDE(const f3mem_t *m, f3regs_t *r);
static int sub_01902A(const f3mem_t *m, f3regs_t *r);
static int sub_019106(const f3mem_t *m, f3regs_t *r);
static int sub_01912E(const f3mem_t *m, f3regs_t *r);
static int sub_0191F0(const f3mem_t *m, f3regs_t *r);
static int sub_01937E(const f3mem_t *m, f3regs_t *r);
static int sub_0193D2(const f3mem_t *m, f3regs_t *r);
static int sub_01947A(const f3mem_t *m, f3regs_t *r);
static int sub_01951A(const f3mem_t *m, f3regs_t *r);
static int sub_019554(const f3mem_t *m, f3regs_t *r);
static int sub_01960E(const f3mem_t *m, f3regs_t *r);
static int sub_019684(const f3mem_t *m, f3regs_t *r);
static int sub_0196AC(const f3mem_t *m, f3regs_t *r);
static int sub_019714(const f3mem_t *m, f3regs_t *r);
static int sub_019716(const f3mem_t *m, f3regs_t *r);
static int sub_01972E(const f3mem_t *m, f3regs_t *r);
static int sub_019730(const f3mem_t *m, f3regs_t *r);
static int sub_0198AA(const f3mem_t *m, f3regs_t *r);
static int sub_0198F6(const f3mem_t *m, f3regs_t *r);
static int sub_019934(const f3mem_t *m, f3regs_t *r);
static int sub_01995C(const f3mem_t *m, f3regs_t *r);
static int sub_0199B8(const f3mem_t *m, f3regs_t *r);
static int sub_0199BA(const f3mem_t *m, f3regs_t *r);
static int sub_019A76(const f3mem_t *m, f3regs_t *r);
static int sub_019A9E(const f3mem_t *m, f3regs_t *r);
static int sub_019AFA(const f3mem_t *m, f3regs_t *r);
static int sub_019AFC(const f3mem_t *m, f3regs_t *r);
static int sub_019BA6(const f3mem_t *m, f3regs_t *r);
static int sub_019C74(const f3mem_t *m, f3regs_t *r);
static int sub_019E6E(const f3mem_t *m, f3regs_t *r);
static int sub_019E96(const f3mem_t *m, f3regs_t *r);
static int sub_019EEC(const f3mem_t *m, f3regs_t *r);
static int sub_019F08(const f3mem_t *m, f3regs_t *r);
static int sub_01A3B6(const f3mem_t *m, f3regs_t *r);
static int sub_01A40A(const f3mem_t *m, f3regs_t *r);
static int sub_01A5BA(const f3mem_t *m, f3regs_t *r);
static int sub_01ABDA(const f3mem_t *m, f3regs_t *r);
static int sub_01ACCE(const f3mem_t *m, f3regs_t *r);
static int sub_019210(const f3mem_t *m, f3regs_t *r);
static int sub_019D1A(const f3mem_t *m, f3regs_t *r);
static int sub_019D4A(const f3mem_t *m, f3regs_t *r);
static int sub_019DB8(const f3mem_t *m, f3regs_t *r);
static int sub_019E0C(const f3mem_t *m, f3regs_t *r);
static int sub_01B41C(const f3mem_t *m, f3regs_t *r);
static int sub_01B446(const f3mem_t *m, f3regs_t *r);
static int sub_01B48A(const f3mem_t *m, f3regs_t *r);
static int sub_01B5EC(const f3mem_t *m, f3regs_t *r);
static int sub_01B61E(const f3mem_t *m, f3regs_t *r);
static int sub_01B646(const f3mem_t *m, f3regs_t *r);
static int sub_01B662(const f3mem_t *m, f3regs_t *r);
static int sub_01BA44(const f3mem_t *m, f3regs_t *r);
static int sub_01BA6E(const f3mem_t *m, f3regs_t *r);
static int sub_01BA84(const f3mem_t *m, f3regs_t *r);
static int sub_01BAB2(const f3mem_t *m, f3regs_t *r);
static int sub_01BAF8(const f3mem_t *m, f3regs_t *r);
static int sub_01BB26(const f3mem_t *m, f3regs_t *r);
static int sub_01CF12(const f3mem_t *m, f3regs_t *r);
static int sub_01CF3E(const f3mem_t *m, f3regs_t *r);
static int sub_01D030(const f3mem_t *m, f3regs_t *r);
static int sub_01D056(const f3mem_t *m, f3regs_t *r);
static int sub_01D07C(const f3mem_t *m, f3regs_t *r);
static int sub_01D0A0(const f3mem_t *m, f3regs_t *r);
static int sub_01D0AE(const f3mem_t *m, f3regs_t *r);
static int sub_01D10A(const f3mem_t *m, f3regs_t *r);
static int sub_01D598(const f3mem_t *m, f3regs_t *r);
static int sub_01D5E4(const f3mem_t *m, f3regs_t *r);
static int sub_01DA50(const f3mem_t *m, f3regs_t *r);
static int sub_01DA88(const f3mem_t *m, f3regs_t *r);
static int sub_01DA9C(const f3mem_t *m, f3regs_t *r);
static int sub_01DB1A(const f3mem_t *m, f3regs_t *r);
static int sub_01DBB4(const f3mem_t *m, f3regs_t *r);
static int sub_01DBEA(const f3mem_t *m, f3regs_t *r);
static int sub_01DC8E(const f3mem_t *m, f3regs_t *r);
static int sub_01DCC6(const f3mem_t *m, f3regs_t *r);
static int sub_01DCDA(const f3mem_t *m, f3regs_t *r);
static int sub_01DDDE(const f3mem_t *m, f3regs_t *r);
static int sub_01DDF2(const f3mem_t *m, f3regs_t *r);
static int sub_0201D2(const f3mem_t *m, f3regs_t *r);
static int sub_021384(const f3mem_t *m, f3regs_t *r);
static int sub_0218C8(const f3mem_t *m, f3regs_t *r);
static int sub_02190A(const f3mem_t *m, f3regs_t *r);
static int sub_021AE0(const f3mem_t *m, f3regs_t *r);
static int sub_021B22(const f3mem_t *m, f3regs_t *r);
static int sub_021C5A(const f3mem_t *m, f3regs_t *r);
static int sub_021C9C(const f3mem_t *m, f3regs_t *r);
static int sub_021DE4(const f3mem_t *m, f3regs_t *r);
static int sub_021E26(const f3mem_t *m, f3regs_t *r);
static int sub_021F24(const f3mem_t *m, f3regs_t *r);
static int sub_021F7C(const f3mem_t *m, f3regs_t *r);
static int sub_021FB8(const f3mem_t *m, f3regs_t *r);
static int sub_022090(const f3mem_t *m, f3regs_t *r);
static int sub_0220DC(const f3mem_t *m, f3regs_t *r);
static int sub_02218C(const f3mem_t *m, f3regs_t *r);
static int sub_0221DE(const f3mem_t *m, f3regs_t *r);
static int sub_0222DE(const f3mem_t *m, f3regs_t *r);
static int sub_02233E(const f3mem_t *m, f3regs_t *r);
static int sub_022366(const f3mem_t *m, f3regs_t *r);
static int sub_0223D0(const f3mem_t *m, f3regs_t *r);
static int sub_0223FA(const f3mem_t *m, f3regs_t *r);
static int sub_02242C(const f3mem_t *m, f3regs_t *r);
static int sub_02361C(const f3mem_t *m, f3regs_t *r);
static int sub_023E3C(const f3mem_t *m, f3regs_t *r);
static int sub_023E88(const f3mem_t *m, f3regs_t *r);
static int sub_023EA0(const f3mem_t *m, f3regs_t *r);
static int sub_023EBA(const f3mem_t *m, f3regs_t *r);
static int sub_023EF4(const f3mem_t *m, f3regs_t *r);
static int sub_023F2C(const f3mem_t *m, f3regs_t *r);
static int sub_02406A(const f3mem_t *m, f3regs_t *r);
static int sub_024082(const f3mem_t *m, f3regs_t *r);
static int sub_024292(const f3mem_t *m, f3regs_t *r);
static int sub_0242BC(const f3mem_t *m, f3regs_t *r);
static int sub_024372(const f3mem_t *m, f3regs_t *r);
static int sub_0243AC(const f3mem_t *m, f3regs_t *r);
static int sub_0243DE(const f3mem_t *m, f3regs_t *r);
static int sub_024404(const f3mem_t *m, f3regs_t *r);
static int sub_02443E(const f3mem_t *m, f3regs_t *r);
static int sub_024478(const f3mem_t *m, f3regs_t *r);
static int sub_02449E(const f3mem_t *m, f3regs_t *r);
static int sub_0244C8(const f3mem_t *m, f3regs_t *r);
static int sub_0244E0(const f3mem_t *m, f3regs_t *r);
static int sub_024518(const f3mem_t *m, f3regs_t *r);
static int sub_0245C0(const f3mem_t *m, f3regs_t *r);
static int sub_024826(const f3mem_t *m, f3regs_t *r);
static int sub_09F25C(const f3mem_t *m, f3regs_t *r);
static int sub_0B55EA(const f3mem_t *m, f3regs_t *r);
static int sub_0B562A(const f3mem_t *m, f3regs_t *r);
static int sub_0B570A(const f3mem_t *m, f3regs_t *r);
static int sub_0B574E(const f3mem_t *m, f3regs_t *r);
static int sub_0B57BA(const f3mem_t *m, f3regs_t *r);
static int sub_0B57D0(const f3mem_t *m, f3regs_t *r);

int Gl_018718(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x01342Cu || r->pc == 0x0130A6u) {
        int rc = r->pc == 0x01342Cu ? clear_strip(m, r, 1) : load_strips(m, r, 1);
        if (rc <= 0)
            return rc;
        /* RTS from the nested task left the outer continuation in PC. */
    }

    switch (r->pc) {
    /* Independent tasks and their saved return PCs. */
    case 0x018B34u:
    case 0x018B3Eu:
    case 0x018B50u:
    case 0x018B62u:
        return sub_018B34(m, r);
    case 0x018B72u:
    case 0x018BA8u:
    case 0x018BB4u:
    case 0x018BD6u:
        return sub_018B72(m, r);
    case 0x018D72u:
    case 0x018D80u:
        return sub_018D72(m, r);
    case 0x018E90u:
    case 0x018E9Eu:
        return sub_018E90(m, r);
    case 0x018FDEu:
    case 0x018FEAu:
    case 0x018FF4u:
    case 0x019006u:
    case 0x01901Eu:
        return sub_018FDE(m, r);
    case 0x01902Au:
    case 0x019034u:
    case 0x01904Cu:
    case 0x019064u:
    case 0x01907Eu:
        return sub_01902A(m, r);
    case 0x01947Au:
    case 0x019484u:
    case 0x019496u:
    case 0x0194D0u:
    case 0x0194DEu:
    case 0x0194EAu:
    case 0x0194F6u:
    case 0x019500u:
        return sub_01947A(m, r);
    case 0x01960Eu:
    case 0x01961Cu:
    case 0x01962Cu:
        return sub_01960E(m, r);
    case 0x019730u:
    case 0x01973Cu:
    case 0x019746u:
    case 0x019758u:
        return sub_019730(m, r);
    case 0x0198F6u:
    case 0x019904u:
        return sub_0198F6(m, r);
    case 0x0199BAu:
    case 0x0199C6u:
    case 0x0199D0u:
    case 0x0199E2u:
        return sub_0199BA(m, r);
    case 0x019AFCu:
    case 0x019B08u:
    case 0x019B12u:
    case 0x019B24u:
        return sub_019AFC(m, r);
    case 0x019E6Eu:
    case 0x019E78u:
        return sub_019E6E(m, r);
    case 0x019E96u:
    case 0x019EBCu:
        return sub_019E96(m, r);
    case 0x019EECu:
    case 0x019EF6u:
        return sub_019EEC(m, r);
    case 0x019F08u:
    case 0x019F16u:
    case 0x019F2Eu:
        return sub_019F08(m, r);
    case 0x01A40Au:
    case 0x01A416u:
    case 0x01A424u:
    case 0x01A440u:
    case 0x01A44Cu:
    case 0x01A462u:
    case 0x01A49Au:
    case 0x01A4B2u:
    case 0x01A4CAu:
    case 0x01A4E2u:
    case 0x01A4F6u:
    case 0x01A50Eu:
    case 0x01A522u:
    case 0x01A53Au:
    case 0x01A552u:
    case 0x01A56Cu:
    case 0x01A580u:
        return sub_01A40A(m, r);
    case 0x01A5BAu:
    case 0x01A5E2u:
    case 0x01A5FCu:
    case 0x01A60Au:
    case 0x01A61Au:
        return sub_01A5BA(m, r);
    case 0x01ABDAu:
    case 0x01ABE8u:
    case 0x01AC00u:
        return sub_01ABDA(m, r);
    case 0x01ACCEu:
    case 0x01ACDEu:
    case 0x01AD48u:
    case 0x01AD78u:
    case 0x01ADA4u:
    case 0x01ADC8u:
    case 0x01ADECu:
        return sub_01ACCE(m, r);
    /* A direct call to a layer handler returns to the stacked PC. */
    case 0x018CE2u:
    case 0x018D26u:
    case 0x018DB0u:
    case 0x018DF4u:
    case 0x018ECEu:
    case 0x018F1Cu:
    case 0x018FDCu:
    case 0x019106u:
    case 0x01912Eu:
    case 0x0191F0u:
    case 0x019210u:
    case 0x01937Eu:
    case 0x0193D2u:
    case 0x01951Au:
    case 0x019554u:
    case 0x019684u:
    case 0x0196ACu:
    case 0x019714u:
    case 0x019716u:
    case 0x01972Eu:
    case 0x0198AAu:
    case 0x019934u:
    case 0x01995Cu:
    case 0x0199B8u:
    case 0x019A76u:
    case 0x019A9Eu:
    case 0x019AFAu:
    case 0x019BA6u:
    case 0x019C74u:
    case 0x019D1Au:
    case 0x019D4Au:
    case 0x019DB8u:
    case 0x019E0Cu:
    {
        int rc = r->pc == 0x019DB8u ? sub_019DB8(m, r) : run_layer(m, r, r->pc);
        if (rc < 0)
            return rc;
        r->pc = rd32(m, r->a[7] - 4u) & 0xFFFFFFu;
        return 0;
    }
    case 0x01A3B6u:
        if (sub_01A3B6(m, r) < 0)
            return -1;
        r->pc = rd32(m, r->a[7] - 4u) & 0xFFFFFFu;
        return 0;

    /* Main stage task. */
    case 0x018718u: goto L_018718;
    case 0x0187C6u: goto L_0187C6;
    case 0x018892u: goto L_018892;
    case 0x018992u: goto L_018992;
    case 0x018A24u: goto L_018A24;
    case 0x018AA8u: goto L_018AA8;
    case 0x018C4Au: goto L_018C4A;
    case 0x018CC6u: goto L_018CC6;
    case 0x01A266u: goto L_01A266;
    case 0x01A30Cu: goto L_01A30C;
    case 0x01A372u: goto L_01A372;
    case 0x01A6CCu: goto L_01A6CC;
    case 0x01A752u: goto L_01A752;
    case 0x01A7B8u: goto L_01A7B8;
    case 0x01A800u: goto L_01A800;
    case 0x01A84Eu: goto L_01A84E;
    case 0x01A900u: goto L_01A900;
    case 0x01A9A0u: goto L_01A9A0;
    case 0x01AA8Eu: goto L_01AA8E;
    case 0x01AB20u: goto L_01AB20;
    case 0x01AB9Cu: goto L_01AB9C;
    case 0x01C100u: goto L_01C100;
    case 0x01C196u: goto L_01C196;
    case 0x01C22Eu: goto L_01C22E;
    case 0x01C29Cu: goto L_01C29C;
    case 0x01C396u: goto L_01C396;
    case 0x01C420u: goto L_01C420;
    case 0x01C460u: goto L_01C460;
    case 0x01C4D0u: goto L_01C4D0;
    case 0x01C520u: goto L_01C520;
    case 0x01C5A4u: goto L_01C5A4;
    case 0x01C688u: goto L_01C688;
    case 0x01C70Eu: goto L_01C70E;
    case 0x01C81Cu: goto L_01C81C;
    case 0x01C87Au: goto L_01C87A;
    case 0x01C8FAu: goto L_01C8FA;
    case 0x01C97Eu: goto L_01C97E;
    case 0x01C9D2u: goto L_01C9D2;
    case 0x020724u: goto L_020724;
    case 0x0207ACu: goto L_0207AC;
    case 0x020882u: goto L_020882;
    case 0x020A3Cu: goto L_020A3C;
    case 0x020B14u: goto L_020B14;
    case 0x020BB4u: goto L_020BB4;
    case 0x020C60u: goto L_020C60;
    case 0x020D20u: goto L_020D20;
    case 0x020DEEu: goto L_020DEE;
    case 0x020E8Cu: goto L_020E8C;
    case 0x020EB2u: goto L_020EB2;
    case 0x020F32u: goto L_020F32;
    case 0x022C34u: goto L_022C34;
    case 0x022EF4u: goto L_022EF4;
    case 0x022F42u: goto L_022F42;
    case 0x023054u: goto L_023054;
    case 0x023164u: goto L_023164;
    case 0x023234u: goto L_023234;
    case 0x0232EEu: goto L_0232EE;
    case 0x023394u: goto L_023394;
    case 0x023420u: goto L_023420;
    case 0x0234CEu: goto L_0234CE;
    case 0x02353Cu: goto L_02353C;
    case 0x023590u: goto L_023590;
    case 0x02360Eu: goto L_02360E;
    case 0x02363Eu: goto L_02363E;
    case 0x023668u: goto L_023668;
    case 0x02367Au: goto L_02367A;
    case 0x023720u: goto L_023720;
    case 0x023766u: goto L_023766;
    case 0x0237E4u: goto L_0237E4;
    default: return -1;
    }

    /* Start stage 3 and install its first layer. */
L_018718:
    r->d[0] = 4u;                                                    /* 0x018718 */
    push_long(m, r, 0x018720u);                                      /* 0x01871A jsr $5a6e.l */
    if (sub_005A6E(m, r) < 0)
        return -1;
    wr8(m, r->a[5] - 0x3CFEu, 0xFFu);                                /* 0x018720 */
    wr16(m, r->a[5] - 0x5CEEu, 3u);                                  /* 0x018724 */
    wr16(m, r->a[5] - 0x5CE4u, 0u);                                  /* 0x01872A */
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x01872E */
    wr8(m, r->a[5] - 0x473Eu, 0u);                                   /* 0x018732 */
    wr16(m, r->a[5] - 0x4740u, 3u);                                  /* 0x018736 */
    push_long(m, r, 0x1036Cu);                                       /* 0x01873C */
    push_word(m, r, 1u);                                             /* 0x018742 */
    push_long(m, r, 0x01874Cu);                                      /* 0x018746 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01874C */
    r->d[1] = 0x1Eu;                                                 /* 0x01874E */
    r->d[0] = set_word(r->d[0], (uint16_t)(0x2984u));                /* 0x018750 */
    r->a[0] = 0x18100u;                                              /* 0x018754 */
    push_long(m, r, 0x01875Cu);                                      /* 0x018758 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x01875C */
    wr32(m, r->a[5] - 0x3D1Cu, 0x9000u);                             /* 0x018764 */
    push_long(m, r, 0x018770u);                                      /* 0x01876C jsr $1327a(pc) */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, 0x018776u);                                      /* 0x018770 jsr $1349a.l */
    if (Gl_01349A(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F18u, 0x700Bu);                             /* 0x018776 */
    wr16(m, r->a[5] - 0x7F1Au, 0x7005u);                             /* 0x01877C */
    wr16(m, r->a[5] - 0x7F1Cu, 0x7002u);                             /* 0x018782 */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7008u);                             /* 0x018788 */
    wr16(m, r->a[5] - 0x7F20u, 0x47AEu);                             /* 0x01878E */
    push_long(m, r, 0x01879Au);                                      /* 0x018794 jsr $13434.l */
    if (Gl_013434(m, r) < 0)
        return -1;
    wr8(m, r->a[5] - 0x5CCCu, 0xFu);                                 /* 0x01879A */
    wr8(m, r->a[5] - 0x5CCAu, 0xFu);                                 /* 0x0187A0 */
    wr8(m, r->a[5] - 0x5CC8u, 0xFu);                                 /* 0x0187A6 */
    wr8(m, r->a[5] - 0x5CD0u, 0u);                                   /* 0x0187AC */
    wr32(m, r->a[5] - 0x4124u, 0x198AAu);                            /* 0x0187B0 */
    wr32(m, r->a[5] - 0x4108u, 0u);                                  /* 0x0187B8 */
    push_word(m, r, 1u);                                             /* 0x0187BC */
    push_long(m, r, 0x0187C6u);                                      /* 0x0187C0 jsr $14f2.l */
    return Gl_0014F2(m, r);

    /* Start the remaining layers and the scroll tasks. */
L_0187C6:
    r->a[7] += 2u;                                                   /* 0x0187C6 */
    wr32(m, r->a[5] - 0x2954u, 0xC00u);                              /* 0x0187C8 */
    wr32(m, r->a[5] - 0x4724u, 0x19BA6u);                            /* 0x0187D0 */
    wr32(m, r->a[5] - 0x4324u, 0x19C74u);                            /* 0x0187D8 */
    wr32(m, r->a[5] - 0x4524u, 0x18DB0u);                            /* 0x0187E0 */
    push_long(m, r, 0x181BAu);                                       /* 0x0187E8 */
    push_word(m, r, 1u);                                             /* 0x0187EE */
    push_long(m, r, 0x0187F8u);                                      /* 0x0187F2 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0187F8 */
    push_long(m, r, 0xA17FCu);                                       /* 0x0187FA */
    push_word(m, r, 0x11u);                                          /* 0x018800 */
    push_long(m, r, 0x01880Au);                                      /* 0x018804 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01880A */
    r->d[7] = 0u;                                                    /* 0x01880C */

    /* Slow the scroll and widen the view after the tile marker. */
L_01880E:
    if (rd32(m, r->a[5] - 0x4108u) != 0x198A2u)                      /* 0x01880E..0x018816 */
        goto L_01881A;
    r->d[7] = 0xFFFFFFFFu;                                           /* 0x018818 */

L_01881A:
    if ((int32_t)r->d[7] >= 0)                                       /* 0x01881A..0x01881C */
        goto L_01883A;
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x01881E */
    r->d[0] -= 0xEu;                                                 /* 0x018822 */
    if ((int32_t)r->d[0] >= (int32_t)0xC0u)                          /* 0x018828..0x01882E */
        goto L_018836;
    r->d[0] = 0xC0u;                                                 /* 0x018830 */

L_018836:
    wr32(m, r->a[5] - 0x2954u, r->d[0]);                             /* 0x018836 */

L_01883A:
    push_long(m, r, r->d[7]);                                        /* 0x01883A movem.l d7, -(a7) */
    push_long(m, r, 0x018844u);                                      /* 0x01883E jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x018844 */
    if ((int32_t)r->d[7] >= 0)                                       /* 0x018848..0x01884A */
        goto L_018874;
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x01884C */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x018854 */
    r->d[0] += 0x40u;                                                /* 0x018858 */
    if ((int32_t)r->d[0] <= (int32_t)0xB700u)                        /* 0x01885E..0x018864 */
        goto L_01886C;
    r->d[0] = 0xB700u;                                               /* 0x018866 */

L_01886C:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x01886C */
    push_long(m, r, 0x018874u);                                      /* 0x018870 jsr $1327a(pc) */
    if (Gl_01327A(m, r) < 0)
        return -1;

L_018874:
    push_long(m, r, 0x018878u);                                      /* 0x018874 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01887Eu);                                      /* 0x018878 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x018884u);                                      /* 0x01887E jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[7] = rd32(m, r->a[7]);                                      /* 0x018884 movem.l (a7)+, d7 */
    r->a[7] += 4u;
    push_word(m, r, 1u);                                             /* 0x018888 */
    push_long(m, r, 0x018892u);                                      /* 0x01888C jsr $14f2.l */
    return Gl_0014F2(m, r);

L_018892:
    r->a[7] += 2u;                                                   /* 0x018892 */
    if (rd32(m, r->a[5] - 0x4124u) != 0u)                            /* 0x018894..0x018898 */
        goto L_01880E;
    if (rd32(m, r->a[5] - 0x4324u) != 0u)                            /* 0x01889C..0x0188A0 */
        goto L_01880E;
    if (rd32(m, r->a[5] - 0x4724u) != 0u)                            /* 0x0188A4..0x0188A8 */
        goto L_01880E;
    if (rd32(m, r->a[5] - 0x2954u) != 0xC0u)                         /* 0x0188AC..0x0188B4 */
        goto L_01880E;
    if (rd32(m, r->a[5] - 0x3D1Cu) != 0xB700u)                       /* 0x0188B8..0x0188C0 */
        goto L_01880E;
    wr16(m, r->a[5] - 0x7F18u, 0x700Bu);                             /* 0x0188C4 */
    wr16(m, r->a[5] - 0x7F1Au, 0x7008u);                             /* 0x0188CA */
    wr16(m, r->a[5] - 0x7F1Eu, 0xB005u);                             /* 0x0188D0 */
    wr16(m, r->a[5] - 0x7F1Cu, 0x7002u);                             /* 0x0188D6 */
    wr16(m, r->a[5] - 0x7F20u, 0x67EEu);                             /* 0x0188DC */
    wr8(m, r->a[5] - 0x5CCCu, 0xFu);                                 /* 0x0188E2 */
    wr8(m, r->a[5] - 0x5CCAu, 0xFu);                                 /* 0x0188E8 */
    wr8(m, r->a[5] - 0x5CC8u, 0xFu);                                 /* 0x0188EE */
    wr8(m, r->a[5] - 0x5CD0u, 0u);                                   /* 0x0188F4 */
    push_long(m, r, 0x0188FEu);                                      /* 0x0188F8 jsr $13454.l */
    if (Gl_013454(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x0188FE */
    wr32(m, r->a[5] - 0x3D1Cu, 0xB700u);                             /* 0x018906 */
    push_long(m, r, 0x018912u);                                      /* 0x01890E jsr $1327a(pc) */
    if (Gl_01327A(m, r) < 0)
        return -1;
    r->d[1] = 0x1Eu;                                                 /* 0x018912 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0x2884u));                /* 0x018914 */
    r->a[0] = 0x18084u;                                              /* 0x018918 */
    push_long(m, r, 0x018920u);                                      /* 0x01891C jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(0x2904u));                /* 0x018920 */
    r->a[0] = 0x180C2u;                                              /* 0x018924 */
    push_long(m, r, 0x01892Cu);                                      /* 0x018928 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(0x2984u));                /* 0x01892C */
    r->a[0] = 0x18100u;                                              /* 0x018930 */
    push_long(m, r, 0x018938u);                                      /* 0x018934 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x3924u, 0u);                                  /* 0x018938 */
    wr32(m, r->a[5] - 0x4124u, 0u);                                  /* 0x01893C */
    wr32(m, r->a[5] - 0x4324u, 0u);                                  /* 0x018940 */
    wr32(m, r->a[5] - 0x4724u, 0u);                                  /* 0x018944 */
    wr8(m, r->a[5] - 0x3EF4u, 0u);                                   /* 0x018948 */
    wr8(m, r->a[5] - 0x40F4u, 0u);                                   /* 0x01894C */
    wr8(m, r->a[5] - 0x42F4u, 0u);                                   /* 0x018950 */
    wr8(m, r->a[5] - 0x46F4u, 0u);                                   /* 0x018954 */
    push_long(m, r, 0x19E96u);                                       /* 0x018958 */
    push_word(m, r, 1u);                                             /* 0x01895E */
    push_long(m, r, 0x018968u);                                      /* 0x018962 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x018968 */
    push_long(m, r, 0x018970u);                                      /* 0x01896A jsr $9ca9c.l */
    if (Gl_09CA9C(m, r) < 0)
        return -1;
    push_long(m, r, 0x018976u);                                      /* 0x018970 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x018976 */
    push_long(m, r, 0x01897Eu);                                      /* 0x01897A jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x018984u);                                      /* 0x01897E jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x018988u);                                      /* 0x018984 jsr $1320e(pc) */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x018988 */
    push_long(m, r, 0x018992u);                                      /* 0x01898C jsr $14f2.l */
    return Gl_0014F2(m, r);

    /* Start the long vertical pan. */
L_018992:
    r->a[7] += 2u;                                                   /* 0x018992 */
    wr32(m, r->a[5] - 0x4724u, 0x191F0u);                            /* 0x018994 */
    wr32(m, r->a[5] - 0x4324u, 0x18ECEu);                            /* 0x01899C */
    wr32(m, r->a[5] - 0x4124u, 0x19106u);                            /* 0x0189A4 */
    push_long(m, r, 0xA19CEu);                                       /* 0x0189AC */
    push_word(m, r, 0xCu);                                           /* 0x0189B2 */
    push_long(m, r, 0x0189BCu);                                      /* 0x0189B6 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0189BC */
    push_long(m, r, 0xA1844u);                                       /* 0x0189BE */
    push_word(m, r, 0xBu);                                           /* 0x0189C4 */
    push_long(m, r, 0x0189CEu);                                      /* 0x0189C8 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0189CE */
    push_long(m, r, 0xA19FAu);                                       /* 0x0189D0 */
    push_word(m, r, 0xBu);                                           /* 0x0189D6 */
    push_long(m, r, 0x0189E0u);                                      /* 0x0189DA jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0189E0 */
    push_long(m, r, 0x19F08u);                                       /* 0x0189E2 */
    push_word(m, r, 1u);                                             /* 0x0189E8 */
    push_long(m, r, 0x0189F2u);                                      /* 0x0189EC jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0189F2 */
    r->d[7] = 0u;                                                    /* 0x0189F4 */

L_0189F6:
    push_long(m, r, r->d[7]);                                        /* 0x0189F6 movem.l d7, -(a7) */
    push_long(m, r, 0x018A00u);                                      /* 0x0189FA jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + 0xC0u);  /* 0x018A00 */
    push_long(m, r, 0x018A0Cu);                                      /* 0x018A08 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x018A12u);                                      /* 0x018A0C jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x018A16u);                                      /* 0x018A12 jsr $1320e(pc) */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[7] = rd32(m, r->a[7]);                                      /* 0x018A16 movem.l (a7)+, d7 */
    r->a[7] += 4u;
    push_word(m, r, 1u);                                             /* 0x018A1A */
    push_long(m, r, 0x018A24u);                                      /* 0x018A1E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_018A24:
    r->a[7] += 2u;                                                   /* 0x018A24 */
    if ((int32_t)r->d[7] < 0)                                        /* 0x018A26..0x018A28 */
        goto L_018A46;
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0xA8000u)     /* 0x018A2A..0x018A32 */
        goto L_018A46;
    r->d[7] = 0xFFFFFFFFu;                                           /* 0x018A34 */
    wr16(m, r->a[5] - 0x5CE4u, 0u);                                  /* 0x018A36 */
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x018A3A */
    wr32(m, r->a[5] - 0x4324u, 0x19D1Au);                            /* 0x018A3E */

L_018A46:
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0xB0000u)     /* 0x018A46..0x018A4E */
        goto L_0189F6;
    push_long(m, r, 0x18B34u);                                       /* 0x018A50 */
    push_word(m, r, 1u);                                             /* 0x018A56 */
    push_long(m, r, 0x018A60u);                                      /* 0x018A5A jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x018A60 */
    r->d[7] = set_word(r->d[7], (uint16_t)(0x167u));                 /* 0x018A62 */
    r->d[6] = 0xC0u;                                                 /* 0x018A66 */

    /* Accelerate until the frame counter expires. */
L_018A6C:
    push_long(m, r, 0x018A72u);                                      /* 0x018A6C jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[6] += 2u;                                                   /* 0x018A72 */
    if ((int32_t)r->d[6] <= (int32_t)0x500u)                         /* 0x018A74..0x018A7A */
        goto L_018A82;
    r->d[6] = 0x500u;                                                /* 0x018A7C */

L_018A82:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[6]); /* 0x018A82 */
    push_long(m, r, r->d[7]);                                        /* 0x018A86 movem.l d6-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x018A8Eu);                                      /* 0x018A8A jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x018A94u);                                      /* 0x018A8E jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x018A9Au);                                      /* 0x018A94 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x018A9A movem.l (a7)+, d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_word(m, r, 1u);                                             /* 0x018A9E */
    push_long(m, r, 0x018AA8u);                                      /* 0x018AA2 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_018AA8:
    r->a[7] += 2u;                                                   /* 0x018AA8 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x018AAA */
    if ((int16_t)r->d[7] >= 0)                                       /* 0x018AAC */
        goto L_018A6C;
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x018AAE */
    wr16(m, r->a[5] - 0x5CE4u, 0u);                                  /* 0x018AB2 */
    wr8(m, r->a[5] - 0x473Eu, 0xFFu);                                /* 0x018AB6 */
    r->d[0] = 0u;                                                    /* 0x018ABA */
    wr32(m, r->a[5] - 0x3924u, r->d[0]);                             /* 0x018ABC */
    wr32(m, r->a[5] - 0x4724u, r->d[0]);                             /* 0x018AC0 */
    wr32(m, r->a[5] - 0x4524u, r->d[0]);                             /* 0x018AC4 */
    wr32(m, r->a[5] - 0x4124u, r->d[0]);                             /* 0x018AC8 */
    wr8(m, r->a[5] - 0x46F4u, 0u);                                   /* 0x018ACC */
    wr8(m, r->a[5] - 0x44F4u, 0u);                                   /* 0x018AD0 */
    wr8(m, r->a[5] - 0x40F4u, 0u);                                   /* 0x018AD4 */
    wr16(m, r->a[5] - 0x7F18u, 0x7008u);                             /* 0x018AD8 */
    wr16(m, r->a[5] - 0x7F1Au, 0x700Bu);                             /* 0x018ADE */
    wr16(m, r->a[5] - 0x7F1Eu, 0xB005u);                             /* 0x018AE4 */
    wr16(m, r->a[5] - 0x7F1Cu, 0x7002u);                             /* 0x018AEA */
    wr16(m, r->a[5] - 0x7F20u, 0x67DEu);                             /* 0x018AF0 */
    wr16(m, r->a[5] - 0x5CE4u, 0u);                                  /* 0x018AF6 */
    r->d[3] = 3u;                                                    /* 0x018AFA */
    r->d[4] = 0u;                                                    /* 0x018AFC */
    push_long(m, r, 0x018B04u);                                      /* 0x018AFE jsr $3a42e.l */
    if (Gl_03A42E(m, r) < 0)
        return -1;
    r->d[3] = 0x3Au;                                                 /* 0x018B04 */
    push_long(m, r, 0x018B0Cu);                                      /* 0x018B06 jsr $3a4a4.l */
    if (Gl_03A4A4(m, r) < 0)
        return -1;
    push_long(m, r, 0x636A2u);                                       /* 0x018B0C */
    push_word(m, r, 1u);                                             /* 0x018B12 */
    push_long(m, r, 0x018B1Cu);                                      /* 0x018B16 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x018B1C */
    push_long(m, r, 0x18B72u);                                       /* 0x018B1E */
    push_word(m, r, 1u);                                             /* 0x018B24 */
    push_long(m, r, 0x018B2Eu);                                      /* 0x018B28 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x018B2E */
    goto L_018BEA;                                                   /* 0x018B30 */

    /* Track the stage event and adjust the speed limit. */
L_018BEA:
    if ((uint16_t)rd16(m, r->a[5] - 0x7F62u) == 0u)                  /* 0x018BEA..0x018BEE */
        goto L_018BF8;
    wr16(m, r->a[5] - 0x7F20u, 0xEEDEu);                             /* 0x018BF0 */
    goto L_018BFE;                                                   /* 0x018BF6 */

L_018BF8:
    wr16(m, r->a[5] - 0x7F20u, 0xEE7Eu);                             /* 0x018BF8 */

L_018BFE:
    r->d[1] = 0x500u;                                                /* 0x018BFE */
    r->d[2] = 2u;                                                    /* 0x018C04 */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE2u) != (uint16_t)1u)        /* 0x018C06..0x018C0C */
        goto L_018C16;
    r->d[1] = 0xC00u;                                                /* 0x018C0E */
    r->d[2] = 4u;                                                    /* 0x018C14 */

L_018C16:
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x018C16 */
    r->d[0] += r->d[2];                                              /* 0x018C1A */
    if ((int32_t)r->d[0] <= (int32_t)r->d[1])                        /* 0x018C1C..0x018C1E */
        goto L_018C22;
    r->d[0] = r->d[1];                                               /* 0x018C20 */

L_018C22:
    wr32(m, r->a[5] - 0x2954u, r->d[0]);                             /* 0x018C22 */
    push_long(m, r, 0x018C2Cu);                                      /* 0x018C26 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x018C2C */
    push_long(m, r, 0x018C34u);                                      /* 0x018C30 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x018C3Au);                                      /* 0x018C34 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x018C40u);                                      /* 0x018C3A jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x018C40 */
    push_long(m, r, 0x018C4Au);                                      /* 0x018C44 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_018C4A:
    r->a[7] += 2u;                                                   /* 0x018C4A */
    if (rd32(m, r->a[5] - 0x4314u) != 0xC000u)                       /* 0x018C4C..0x018C54 */
        goto L_018BEA;
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) == 0u)                  /* 0x018C56..0x018C5A */
        goto L_018BEA;
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != (uint16_t)1u)        /* 0x018C5C..0x018C62 */
        goto L_018C70;
    push_long(m, r, 0x018C6Au);                                      /* 0x018C64 jsr $5a90.l */
    if (Gl_005A90(m, r) < 0)
        return -1;
    r->d[7] = set_word(r->d[7], (uint16_t)(0x168u));                 /* 0x018C6A */
    goto L_018C7A;                                                   /* 0x018C6E */

L_018C70:
    push_long(m, r, 0x018C76u);                                      /* 0x018C70 jsr $5ab2.l */
    if (Gl_005AB2(m, r) < 0)
        return -1;
    r->d[7] = set_word(r->d[7], (uint16_t)(0x78u));                  /* 0x018C76 */

    /* Count down the music transition. */
L_018C7A:
    if ((uint16_t)rd16(m, r->a[5] - 0x7F62u) == 0u)                  /* 0x018C7A..0x018C7E */
        goto L_018C88;
    wr16(m, r->a[5] - 0x7F20u, 0xEEDEu);                             /* 0x018C80 */
    goto L_018C8E;                                                   /* 0x018C86 */

L_018C88:
    wr16(m, r->a[5] - 0x7F20u, 0xEE7Eu);                             /* 0x018C88 */

L_018C8E:
    push_long(m, r, r->d[7]);                                        /* 0x018C8E movem.l d7, -(a7) */
    push_long(m, r, 0x018C98u);                                      /* 0x018C92 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x018C98 */
    push_long(m, r, 0x018CA0u);                                      /* 0x018C9C jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x018CA6u);                                      /* 0x018CA0 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x018CACu);                                      /* 0x018CA6 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[7] = rd32(m, r->a[7]);                                      /* 0x018CAC movem.l (a7)+, d7 */
    r->a[7] += 4u;
    if ((uint16_t)r->d[7] != (uint16_t)8u)                           /* 0x018CB0..0x018CB4 */
        goto L_018CBC;
    push_long(m, r, 0x018CBCu);                                      /* 0x018CB6 jsr $5a90.l */
    if (Gl_005A90(m, r) < 0)
        return -1;

L_018CBC:
    push_word(m, r, 1u);                                             /* 0x018CBC */
    push_long(m, r, 0x018CC6u);                                      /* 0x018CC0 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_018CC6:
    r->a[7] += 2u;                                                   /* 0x018CC6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x018CC8 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_018C7A;
    if ((int8_t)rd8(m, r->a[5] - 0x5D1Cu) < 0)                       /* 0x018CCC..0x018CD0 */
        goto L_018CD6;
    r->d[7] = 0u;                                                    /* 0x018CD2 */
    goto L_018C7A;                                                   /* 0x018CD4 */

L_018CD6:
    wr16(m, r->a[5] - 0x5CE4u, 0xFFFFu);                             /* 0x018CD6 */
    goto L_01A258;                                                   /* 0x018CDC */

    /* Stage 4 setup. */
L_01A258:
    wr8(m, r->a[5] - 0x3CFEu, 0u);                                   /* 0x01A258 */
    push_word(m, r, 1u);                                             /* 0x01A25C */
    push_long(m, r, 0x01A266u);                                      /* 0x01A260 jsr $152c.l */
    if (Gl_00152C(m, r) < 0)
        return Gl_0014F2(m, r);

L_01A266:
    r->a[7] += 2u;                                                   /* 0x01A266 */
    wr16(m, r->a[5] - 0x5CEEu, 4u);                                  /* 0x01A268 */
    r->d[0] = 5u;                                                    /* 0x01A26E */
    push_long(m, r, 0x01A276u);                                      /* 0x01A270 jsr $5a6e.l */
    if (sub_005A6E(m, r) < 0)
        return -1;
    push_long(m, r, 0x3D68Eu);                                       /* 0x01A276 */
    push_word(m, r, 1u);                                             /* 0x01A27C */
    push_long(m, r, 0x01A286u);                                      /* 0x01A280 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01A286 */
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x01A288 */
    wr32(m, r->a[5] - 0x3D1Cu, 0xB700u);                             /* 0x01A290 */
    push_long(m, r, 0x01A29Cu);                                      /* 0x01A298 jsr $1327a(pc) */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A2A2u);                                      /* 0x01A29C jsr $1349a.l */
    if (Gl_01349A(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F18u, 0x5008u);                             /* 0x01A2A2 */
    wr16(m, r->a[5] - 0x7F1Au, 0x700Bu);                             /* 0x01A2A8 */
    wr16(m, r->a[5] - 0x7F1Cu, 0x5005u);                             /* 0x01A2AE */
    wr16(m, r->a[5] - 0x7F1Eu, 0x5002u);                             /* 0x01A2B4 */
    wr16(m, r->a[5] - 0x7F20u, 0xDDDDu);                             /* 0x01A2BA */
    wr8(m, r->a[5] - 0x5CCCu, 0xFu);                                 /* 0x01A2C0 */
    wr8(m, r->a[5] - 0x5CCAu, 0xFu);                                 /* 0x01A2C6 */
    wr8(m, r->a[5] - 0x5CC8u, 0xFu);                                 /* 0x01A2CC */
    wr8(m, r->a[5] - 0x5CD0u, 0u);                                   /* 0x01A2D2 */
    push_long(m, r, 0x01A2DCu);                                      /* 0x01A2D6 jsr $13454.l */
    if (Gl_013454(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F2Cu, rd16(m, r->a[5] - 0x7F2Cu) | 0x3Cu);  /* 0x01A2DC */
    wr16(m, r->a[5] - 0x7F22u, rd16(m, r->a[5] - 0x7F22u) | 0x6000u); /* 0x01A2E2 */
    push_long(m, r, 0x01A2EEu);                                      /* 0x01A2E8 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x01A2EE */
    push_long(m, r, 0x01A2F6u);                                      /* 0x01A2F2 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A2FCu);                                      /* 0x01A2F6 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A302u);                                      /* 0x01A2FC jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A302 */
    push_long(m, r, 0x01A30Cu);                                      /* 0x01A306 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A30C:
    r->a[7] += 2u;                                                   /* 0x01A30C */
    push_long(m, r, 0x1A40Au);                                       /* 0x01A30E */
    push_word(m, r, 1u);                                             /* 0x01A314 */
    push_long(m, r, 0x01A31Eu);                                      /* 0x01A318 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01A31E */
    push_long(m, r, 0x9DC10u);                                       /* 0x01A320 */
    push_word(m, r, 1u);                                             /* 0x01A326 */
    push_long(m, r, 0x01A330u);                                      /* 0x01A32A jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01A330 */
    wr16(m, r->a[5] - 0x5CE4u, 0xFFFFu);                             /* 0x01A332 */
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x01A338 */
    wr32(m, r->a[5] - 0x2950u, 0u);                                  /* 0x01A33C */
    wr32(m, r->a[5] - 0x2954u, 0xC00u);                              /* 0x01A340 */
    r->d[7] = 0u;                                                    /* 0x01A348 */
    r->d[6] = 0xC000u;                                               /* 0x01A34A */

L_01A350:
    push_long(m, r, 0x01A354u);                                      /* 0x01A350 jsr $1a3b6(pc) */
    if (sub_01A3B6(m, r) < 0)
        return -1;
    if ((r->d[7] & 1u) != 0u)                                        /* 0x01A354..0x01A358 */
        goto L_01A368;
    if ((int32_t)r->d[6] >= 0)                                       /* 0x01A35A..0x01A35C */
        goto L_01A368;
    wr16(m, r->a[5] - 0x7F1Au, 0xB00Bu);                             /* 0x01A35E */
    r->d[7] = r->d[7] | 1u;                                          /* 0x01A364 */

L_01A368:
    push_word(m, r, 1u);                                             /* 0x01A368 */
    push_long(m, r, 0x01A372u);                                      /* 0x01A36C jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A372:
    r->a[7] += 2u;                                                   /* 0x01A372 */
    if ((int32_t)r->d[6] >= (int32_t)0xFFFF8000u)                    /* 0x01A374..0x01A37A */
        goto L_01A350;
    push_long(m, r, 0x1A5BAu);                                       /* 0x01A37C */
    push_word(m, r, 1u);                                             /* 0x01A382 */
    push_long(m, r, 0x01A38Cu);                                      /* 0x01A386 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01A38C */
    wr16(m, r->a[5] - 0x5CE4u, 0u);                                  /* 0x01A38E */
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x01A392 */
    wr8(m, r->a[5] - 0x473Eu, 0u);                                   /* 0x01A396 */
    wr16(m, r->a[5] - 0x4740u, 4u);                                  /* 0x01A39A */
    push_long(m, r, 0x1036Cu);                                       /* 0x01A3A0 */
    push_word(m, r, 1u);                                             /* 0x01A3A6 */
    push_long(m, r, 0x01A3B0u);                                      /* 0x01A3AA jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01A3B0 */
    goto L_01A64A;                                                   /* 0x01A3B2 */

    /* Switch the display and begin the next scroll sequence. */
L_01A64A:
    wr16(m, r->a[5] - 0x7F1Au, 0xB00Bu);                             /* 0x01A64A */
    wr16(m, r->a[5] - 0x7F1Cu, 0x7008u);                             /* 0x01A650 */
    wr16(m, r->a[5] - 0x7F18u, 0x7005u);                             /* 0x01A656 */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7004u);                             /* 0x01A65C */
    wr16(m, r->a[5] - 0x7F20u, 0x27ADu);                             /* 0x01A662 */
    wr16(m, r->a[5] - 0x7F28u, 0x7800u);                             /* 0x01A668 */
    wr8(m, r->a[5] - 0x5CCCu, 0xFu);                                 /* 0x01A66E */
    wr8(m, r->a[5] - 0x5CCAu, 0xFu);                                 /* 0x01A674 */
    wr8(m, r->a[5] - 0x5CC8u, 0xFu);                                 /* 0x01A67A */
    wr8(m, r->a[5] - 0x5CD0u, 0u);                                   /* 0x01A680 */
    push_long(m, r, 0x01A68Au);                                      /* 0x01A684 jsr $13454.l */
    if (Gl_013454(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x01A68A */
    wr32(m, r->a[5] - 0x3D1Cu, 0xB700u);                             /* 0x01A692 */
    push_long(m, r, 0x01A69Eu);                                      /* 0x01A69A jsr $1327a(pc) */
    if (Gl_01327A(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x4124u, 0x1B41Cu);                            /* 0x01A69E */
    wr32(m, r->a[5] - 0x4108u, 0u);                                  /* 0x01A6A6 */
    push_long(m, r, 0x01A6B0u);                                      /* 0x01A6AA jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x01A6B0 */
    push_long(m, r, 0x01A6B8u);                                      /* 0x01A6B4 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A6BEu);                                      /* 0x01A6B8 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A6C2u);                                      /* 0x01A6BE jsr $1320e(pc) */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A6C2 */
    push_long(m, r, 0x01A6CCu);                                      /* 0x01A6C6 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A6CC:
    r->a[7] += 2u;                                                   /* 0x01A6CC */
    push_long(m, r, 0xA1FF6u);                                       /* 0x01A6CE */
    push_word(m, r, 0xCu);                                           /* 0x01A6D4 */
    push_long(m, r, 0x01A6DEu);                                      /* 0x01A6D8 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01A6DE */
    push_long(m, r, 0xA1B3Eu);                                       /* 0x01A6E0 */
    push_word(m, r, 0xBu);                                           /* 0x01A6E6 */
    push_long(m, r, 0x01A6F0u);                                      /* 0x01A6EA jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01A6F0 */
    push_long(m, r, 0xA1D62u);                                       /* 0x01A6F2 */
    push_word(m, r, 0xBu);                                           /* 0x01A6F8 */
    push_long(m, r, 0x01A702u);                                      /* 0x01A6FC jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01A702 */
    push_long(m, r, 0x1ABDAu);                                       /* 0x01A704 */
    push_word(m, r, 1u);                                             /* 0x01A70A */
    push_long(m, r, 0x01A714u);                                      /* 0x01A70E jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01A714 */
    r->d[7] = rd32(m, r->a[5] - 0x2954u);                            /* 0x01A716 */

L_01A71A:
    push_long(m, r, 0x01A720u);                                      /* 0x01A71A jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[1] = 0xE0u;                                                 /* 0x01A720 */
    r->d[7] -= 6u;                                                   /* 0x01A726 */
    if ((int32_t)r->d[7] >= (int32_t)r->d[1])                        /* 0x01A728..0x01A72A */
        goto L_01A72E;
    r->d[7] = r->d[1];                                               /* 0x01A72C */

L_01A72E:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x01A72E */
    push_long(m, r, r->d[7]);                                        /* 0x01A732 movem.l d7, -(a7) */
    push_long(m, r, 0x01A73Au);                                      /* 0x01A736 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A740u);                                      /* 0x01A73A jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A744u);                                      /* 0x01A740 jsr $1320e(pc) */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[7] = rd32(m, r->a[7]);                                      /* 0x01A744 movem.l (a7)+, d7 */
    r->a[7] += 4u;
    push_word(m, r, 1u);                                             /* 0x01A748 */
    push_long(m, r, 0x01A752u);                                      /* 0x01A74C jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A752:
    r->a[7] += 2u;                                                   /* 0x01A752 */
    if (rd32(m, r->a[5] - 0x4108u) != 0x1B8D6u)                      /* 0x01A754..0x01A75C */
        goto L_01A71A;
    wr32(m, r->a[5] - 0x3CFCu, 0u);                                  /* 0x01A75E */
    wr32(m, r->a[5] - 0x4724u, 0x1BA44u);                            /* 0x01A762 */
    wr32(m, r->a[5] - 0x4524u, 0x1BA84u);                            /* 0x01A76A */
    wr32(m, r->a[5] - 0x4324u, 0x1BAF8u);                            /* 0x01A772 */
    wr16(m, r->a[5] - 0x7F1Au, 0x700Bu);                             /* 0x01A77A */
    push_long(m, r, 0xA205Eu);                                       /* 0x01A780 */
    push_word(m, r, 0xCu);                                           /* 0x01A786 */
    push_long(m, r, 0x01A790u);                                      /* 0x01A78A jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01A790 */

L_01A792:
    push_long(m, r, 0x01A798u);                                      /* 0x01A792 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + 0xE0u);  /* 0x01A798 */
    push_long(m, r, 0x01A7A4u);                                      /* 0x01A7A0 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A7AAu);                                      /* 0x01A7A4 jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A7AEu);                                      /* 0x01A7AA jsr $1320e(pc) */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A7AE */
    push_long(m, r, 0x01A7B8u);                                      /* 0x01A7B2 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A7B8:
    r->a[7] += 2u;                                                   /* 0x01A7B8 */
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x167000u)    /* 0x01A7BA..0x01A7C2 */
        goto L_01A792;
    r->d[7] = 0xE0u;                                                 /* 0x01A7C4 */

L_01A7CA:
    r->d[7] -= 1u;                                                   /* 0x01A7CA */
    if ((int32_t)r->d[7] >= (int32_t)0x60u)                          /* 0x01A7CC..0x01A7D2 */
        goto L_01A7D6;
    r->d[7] = 0x60u;                                                 /* 0x01A7D4 */

L_01A7D6:
    push_long(m, r, 0x01A7DCu);                                      /* 0x01A7D6 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x01A7DC */
    push_long(m, r, r->d[7]);                                        /* 0x01A7E0 movem.l d7, -(a7) */
    push_long(m, r, 0x01A7E8u);                                      /* 0x01A7E4 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A7EEu);                                      /* 0x01A7E8 jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A7F2u);                                      /* 0x01A7EE jsr $1320e(pc) */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[7] = rd32(m, r->a[7]);                                      /* 0x01A7F2 movem.l (a7)+, d7 */
    r->a[7] += 4u;
    push_word(m, r, 1u);                                             /* 0x01A7F6 */
    push_long(m, r, 0x01A800u);                                      /* 0x01A7FA jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A800:
    r->a[7] += 2u;                                                   /* 0x01A800 */
    if (rd32(m, r->a[5] - 0x3CFCu) != 0u)                            /* 0x01A802..0x01A806 */
        goto L_01A812;
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x17D000u)    /* 0x01A808..0x01A810 */
        goto L_01A7CA;

L_01A812:
    r->d[7] = 0x60u;                                                 /* 0x01A812 */

L_01A814:
    r->d[7] += 3u;                                                   /* 0x01A814 */
    if ((int32_t)r->d[7] <= (int32_t)0x300u)                         /* 0x01A816..0x01A81C */
        goto L_01A824;
    r->d[7] = 0x300u;                                                /* 0x01A81E */

L_01A824:
    push_long(m, r, 0x01A82Au);                                      /* 0x01A824 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x01A82A */
    push_long(m, r, r->d[7]);                                        /* 0x01A82E movem.l d7, -(a7) */
    push_long(m, r, 0x01A836u);                                      /* 0x01A832 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A83Cu);                                      /* 0x01A836 jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A840u);                                      /* 0x01A83C jsr $1320e(pc) */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[7] = rd32(m, r->a[7]);                                      /* 0x01A840 movem.l (a7)+, d7 */
    r->a[7] += 4u;
    push_word(m, r, 1u);                                             /* 0x01A844 */
    push_long(m, r, 0x01A84Eu);                                      /* 0x01A848 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A84E:
    r->a[7] += 2u;                                                   /* 0x01A84E */
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x1B8000u)    /* 0x01A850..0x01A858 */
        goto L_01A814;
    wr16(m, r->a[5] - 0x7F18u, 0x700Au);                             /* 0x01A85A */
    wr16(m, r->a[5] - 0x7F1Au, 0x7008u);                             /* 0x01A860 */
    wr16(m, r->a[5] - 0x7F1Cu, 0x7006u);                             /* 0x01A866 */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7004u);                             /* 0x01A86C */
    wr16(m, r->a[5] - 0x7F20u, 0x9DDDu);                             /* 0x01A872 */
    wr16(m, r->a[5] - 0x7F28u, 0x7000u);                             /* 0x01A878 */
    push_long(m, r, 0x01A884u);                                      /* 0x01A87E jsr $13454.l */
    if (Gl_013454(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x4724u, 0u);                                  /* 0x01A884 */
    wr32(m, r->a[5] - 0x4524u, 0u);                                  /* 0x01A888 */
    wr32(m, r->a[5] - 0x4324u, 0u);                                  /* 0x01A88C */
    wr8(m, r->a[5] - 0x46F4u, 0u);                                   /* 0x01A890 */
    wr8(m, r->a[5] - 0x44F4u, 0u);                                   /* 0x01A894 */
    wr8(m, r->a[5] - 0x42F4u, 0u);                                   /* 0x01A898 */
    push_long(m, r, 0x1AE46u);                                       /* 0x01A89C */
    push_word(m, r, 1u);                                             /* 0x01A8A2 */
    push_long(m, r, 0x01A8ACu);                                      /* 0x01A8A6 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01A8AC */
    wr32(m, r->a[5] - 0x2960u, 0u);                                  /* 0x01A8AE */

L_01A8B2:
    push_long(m, r, 0x01A8B8u);                                      /* 0x01A8B2 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + 0x300u); /* 0x01A8B8 */
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x01A8C0 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x01A8C8 */
    r->d[0] -= 0x40u;                                                /* 0x01A8CC */
    if ((int32_t)r->d[0] >= (int32_t)0x7000u)                        /* 0x01A8D2..0x01A8D8 */
        goto L_01A8E0;
    r->d[0] = 0x7000u;                                               /* 0x01A8DA */

L_01A8E0:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x01A8E0 */
    push_long(m, r, 0x01A8E8u);                                      /* 0x01A8E4 jsr $1327a(pc) */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A8ECu);                                      /* 0x01A8E8 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A8F2u);                                      /* 0x01A8EC jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A8F6u);                                      /* 0x01A8F2 jsr $1320e(pc) */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A8F6 */
    push_long(m, r, 0x01A900u);                                      /* 0x01A8FA jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A900:
    r->a[7] += 2u;                                                   /* 0x01A900 */
    /* 0x01A902 flags replaced by the following comparison. */
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x1E5000u)    /* 0x01A90A..0x01A912 */
        goto L_01A8B2;
    r->d[7] = 0x300u;                                                /* 0x01A914 */
    r->d[6] = 0u;                                                    /* 0x01A91A */
    r->d[5] = 0u;                                                    /* 0x01A91C */

L_01A91E:
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) >= (int32_t)0x3B000u)    /* 0x01A91E..0x01A926 */
        goto L_01A9A6;
    push_long(m, r, 0x01A930u);                                      /* 0x01A92A jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[7] += 1u;                                                   /* 0x01A930 */
    if ((int32_t)r->d[7] <= (int32_t)0x400u)                         /* 0x01A932..0x01A938 */
        goto L_01A940;
    r->d[7] = 0x400u;                                                /* 0x01A93A */

L_01A940:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x01A940 */
    r->d[6] += 4u;                                                   /* 0x01A944 */
    if ((int32_t)r->d[6] <= (int32_t)0x120u)                         /* 0x01A946..0x01A94C */
        goto L_01A954;
    r->d[6] = 0x120u;                                                /* 0x01A94E */

L_01A954:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x01A954 */
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x01A958 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x01A960 */
    r->d[0] -= 0x40u;                                                /* 0x01A964 */
    if ((int32_t)r->d[0] >= (int32_t)0x7000u)                        /* 0x01A96A..0x01A970 */
        goto L_01A978;
    r->d[0] = 0x7000u;                                               /* 0x01A972 */

L_01A978:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x01A978 */
    push_long(m, r, 0x01A980u);                                      /* 0x01A97C jsr $1327a(pc) */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, r->d[7]);                                        /* 0x01A980 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x01A988u);                                      /* 0x01A984 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A98Eu);                                      /* 0x01A988 jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A992u);                                      /* 0x01A98E jsr $1320e(pc) */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x01A992 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x01A996 */
    push_long(m, r, 0x01A9A0u);                                      /* 0x01A99A jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A9A0:
    r->a[7] += 2u;                                                   /* 0x01A9A0 */
    goto L_01A91E;                                                   /* 0x01A9A2 */

L_01A9A6:
    wr16(m, r->a[5] - 0x5CE2u, 0xFFFFu);                             /* 0x01A9A6 */
    push_long(m, r, 0x1AE14u);                                       /* 0x01A9AC */
    push_word(m, r, 1u);                                             /* 0x01A9B2 */
    push_long(m, r, 0x01A9BCu);                                      /* 0x01A9B6 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01A9BC */
    r->d[5] = 0u;                                                    /* 0x01A9BE */

L_01A9C0:
    push_long(m, r, 0x01A9C6u);                                      /* 0x01A9C0 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((uint8_t)r->d[5] != 0u)                                      /* 0x01A9C6..0x01A9C8 */
        goto L_01A9E8;
    if ((int32_t)r->d[7] > (int32_t)0x300u)                          /* 0x01A9CA..0x01A9D0 */
        goto L_01A9E8;
    r->d[0] = 0u;                                                    /* 0x01A9D2 */
    r->d[1] = 0x18800u;                                              /* 0x01A9D4 */
    r->d[2] = 0u;                                                    /* 0x01A9DA */
    r->d[3] = 4u;                                                    /* 0x01A9DC */
    r->d[4] = 0u;                                                    /* 0x01A9DE */
    push_long(m, r, 0x01A9E6u);                                      /* 0x01A9E0 jsr $3a42e.l */
    if (Gl_03A42E(m, r) < 0)
        return -1;
    r->d[5] = 0xFFFFFFFFu;                                           /* 0x01A9E6 */

L_01A9E8:
    if (rd32(m, r->a[5] - 0x2960u) != 0x40000u)                      /* 0x01A9E8..0x01A9F0 */
        goto L_01A9FE;
    r->d[7] -= 3u;                                                   /* 0x01A9F2 */
    if ((int32_t)r->d[7] >= (int32_t)0x40u)                          /* 0x01A9F4..0x01A9FA */
        goto L_01A9FE;
    r->d[7] = 0x40u;                                                 /* 0x01A9FC */

L_01A9FE:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x01A9FE */
    r->d[0] = 0x40000u;                                              /* 0x01AA02 */
    r->d[0] -= rd32(m, r->a[5] - 0x2960u);                           /* 0x01AA08 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6u);                    /* 0x01AA0C */
    if ((int32_t)r->d[0] >= (int32_t)0x120u)                         /* 0x01AA0E..0x01AA14 */
        goto L_01AA26;
    r->d[6] = r->d[0];                                               /* 0x01AA16 */
    if ((int32_t)r->d[6] >= (int32_t)0x80u)                          /* 0x01AA18..0x01AA1E */
        goto L_01AA26;
    r->d[6] = 0x80u;                                                 /* 0x01AA20 */

L_01AA26:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x01AA26 */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) <= (int32_t)0x40000u)    /* 0x01AA2A..0x01AA32 */
        goto L_01AA3C;
    wr32(m, r->a[5] - 0x2960u, 0x40000u);                            /* 0x01AA34 */

L_01AA3C:
    if (rd32(m, r->a[5] - 0x2960u) != 0x40000u)                      /* 0x01AA3C..0x01AA44 */
        goto L_01AA6E;
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x01AA46 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x01AA4E */
    r->d[0] += 0x40u;                                                /* 0x01AA52 */
    if ((int32_t)r->d[0] <= (int32_t)0x8800u)                        /* 0x01AA58..0x01AA5E */
        goto L_01AA66;
    r->d[0] = 0x8800u;                                               /* 0x01AA60 */

L_01AA66:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x01AA66 */
    push_long(m, r, 0x01AA6Eu);                                      /* 0x01AA6A jsr $1327a(pc) */
    if (Gl_01327A(m, r) < 0)
        return -1;

L_01AA6E:
    push_long(m, r, r->d[7]);                                        /* 0x01AA6E movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x01AA76u);                                      /* 0x01AA72 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01AA7Cu);                                      /* 0x01AA76 jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x01AA80u);                                      /* 0x01AA7C jsr $1320e(pc) */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x01AA80 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x01AA84 */
    push_long(m, r, 0x01AA8Eu);                                      /* 0x01AA88 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01AA8E:
    r->a[7] += 2u;                                                   /* 0x01AA8E */
    if (rd32(m, r->a[5] - 0x2960u) != 0x40000u)                      /* 0x01AA90..0x01AA98 */
        goto L_01A9C0;
    if (r->d[7] != 0x40u)                                            /* 0x01AA9C..0x01AAA2 */
        goto L_01A9C0;
    wr16(m, r->a[5] - 0x7F18u, 0x7002u);                             /* 0x01AAA6 */
    wr16(m, r->a[5] - 0x7F1Au, 0x7008u);                             /* 0x01AAAC */
    wr16(m, r->a[5] - 0x7F1Cu, 0x7006u);                             /* 0x01AAB2 */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7004u);                             /* 0x01AAB8 */
    wr16(m, r->a[5] - 0x7F20u, 0xD3DDu);                             /* 0x01AABE */
    push_long(m, r, 0x01AACAu);                                      /* 0x01AAC4 jsr $13454.l */
    if (Gl_013454(m, r) < 0)
        return -1;
    push_long(m, r, 0x1B086u);                                       /* 0x01AACA */
    push_word(m, r, 1u);                                             /* 0x01AAD0 */
    push_long(m, r, 0x01AADAu);                                      /* 0x01AAD4 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01AADA */
    wr8(m, r->a[5] - 0x473Eu, 0xFFu);                                /* 0x01AADC */
    wr32(m, r->a[5] - 0x2954u, 0x40u);                               /* 0x01AAE0 */

L_01AAE8:
    push_long(m, r, 0x01AAEEu);                                      /* 0x01AAE8 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x01AAEE */
    if ((int16_t)rd16(m, r->a[5] - 0x5CE2u) < 0)                     /* 0x01AAF2..0x01AAF6 */
        goto L_01AB08;
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE2u) == 0u)                  /* 0x01AAF8 */
        goto L_01AB08;
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x01AAFA */
    r->d[0] -= 1u;                                                   /* 0x01AAFE */
    if ((int32_t)r->d[0] >= 0)                                       /* 0x01AB00 */
        goto L_01AB04;
    r->d[0] = 0u;                                                    /* 0x01AB02 */

L_01AB04:
    wr32(m, r->a[5] - 0x2954u, r->d[0]);                             /* 0x01AB04 */

L_01AB08:
    push_long(m, r, 0x01AB0Cu);                                      /* 0x01AB08 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01AB12u);                                      /* 0x01AB0C jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x01AB16u);                                      /* 0x01AB12 jsr $1320e(pc) */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01AB16 */
    push_long(m, r, 0x01AB20u);                                      /* 0x01AB1A jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01AB20:
    r->a[7] += 2u;                                                   /* 0x01AB20 */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) == 0u)                  /* 0x01AB22..0x01AB26 */
        goto L_01AAE8;
    push_long(m, r, 0x01AB2Eu);                                      /* 0x01AB28 jsr $5a90.l */
    if (Gl_005A90(m, r) < 0)
        return -1;
    r->d[6] = 0u;                                                    /* 0x01AB2E */

L_01AB30:
    push_long(m, r, 0x01AB36u);                                      /* 0x01AB30 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x01AB36 */
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x01AB3A */
    r->d[0] += 1u;                                                   /* 0x01AB3E */
    if ((int32_t)r->d[0] <= (int32_t)0x80u)                          /* 0x01AB40..0x01AB46 */
        goto L_01AB4E;
    r->d[0] = 0x80u;                                                 /* 0x01AB48 */

L_01AB4E:
    wr32(m, r->a[5] - 0x2954u, r->d[0]);                             /* 0x01AB4E */
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x01AB52 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x01AB5A */
    r->d[0] -= 0x40u;                                                /* 0x01AB5E */
    if ((int32_t)r->d[0] >= (int32_t)0x7000u)                        /* 0x01AB64..0x01AB6A */
        goto L_01AB72;
    r->d[0] = 0x7000u;                                               /* 0x01AB6C */

L_01AB72:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x01AB72 */
    push_long(m, r, 0x01AB7Cu);                                      /* 0x01AB76 jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, r->d[7]);                                        /* 0x01AB7C movem.l d6-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x01AB84u);                                      /* 0x01AB80 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01AB8Au);                                      /* 0x01AB84 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x01AB8Eu);                                      /* 0x01AB8A jsr $1320e(pc) */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x01AB8E movem.l (a7)+, d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_word(m, r, 1u);                                             /* 0x01AB92 */
    push_long(m, r, 0x01AB9Cu);                                      /* 0x01AB96 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01AB9C:
    r->a[7] += 2u;                                                   /* 0x01AB9C */
    if ((int8_t)r->d[6] < 0)                                         /* 0x01AB9E..0x01ABA0 */
        goto L_01ABBE;
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != (uint16_t)2u)        /* 0x01ABA2..0x01ABA8 */
        goto L_01ABBE;
    push_long(m, r, 0x1ACCEu);                                       /* 0x01ABAA */
    push_word(m, r, 1u);                                             /* 0x01ABB0 */
    push_long(m, r, 0x01ABBAu);                                      /* 0x01ABB4 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01ABBA */
    r->d[6] = 0xFFFFFFFFu;                                           /* 0x01ABBC */

L_01ABBE:
    if ((int16_t)rd16(m, r->a[5] - 0x5CE4u) >= 0)                    /* 0x01ABBE..0x01ABC2 */
        goto L_01AB30;
    if ((int8_t)rd8(m, r->a[5] - 0x5D1Cu) >= 0)                      /* 0x01ABC6..0x01ABCA */
        goto L_01AB30;
    wr16(m, r->a[5] - 0x5CE4u, 0xFFFFu);                             /* 0x01ABCE */
    goto L_01C0C4;                                                   /* 0x01ABD4 */

    /* Stage 5 setup. */
L_01C0C4:
    wr8(m, r->a[5] - 0x3CFEu, 0u);                                   /* 0x01C0C4 */
    wr16(m, r->a[5] - 0x5CEEu, 5u);                                  /* 0x01C0C8 */
    r->d[7] = set_word(r->d[7], (uint16_t)(7u));                     /* 0x01C0CE */

L_01C0D2:
    push_long(m, r, r->d[7]);                                        /* 0x01C0D2 movem.l d7, -(a7) */
    push_long(m, r, 0x01C0DCu);                                      /* 0x01C0D6 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x01C0DC */
    push_long(m, r, 0x01C0E6u);                                      /* 0x01C0E0 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C0ECu);                                      /* 0x01C0E6 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C0F2u);                                      /* 0x01C0EC jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[7] = rd32(m, r->a[7]);                                      /* 0x01C0F2 movem.l (a7)+, d7 */
    r->a[7] += 4u;
    push_word(m, r, 1u);                                             /* 0x01C0F6 */
    push_long(m, r, 0x01C100u);                                      /* 0x01C0FA jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C100:
    r->a[7] += 2u;                                                   /* 0x01C100 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x01C102 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_01C0D2;
    r->d[0] = 6u;                                                    /* 0x01C106 */
    push_long(m, r, 0x01C10Eu);                                      /* 0x01C108 jsr $5a6e.l */
    if (sub_005A6E(m, r) < 0)
        return -1;
    push_long(m, r, 0x3D68Eu);                                       /* 0x01C10E */
    push_word(m, r, 1u);                                             /* 0x01C114 */
    push_long(m, r, 0x01C11Eu);                                      /* 0x01C118 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01C11E */
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x01C120 */
    wr32(m, r->a[5] - 0x3D1Cu, 0x7000u);                             /* 0x01C128 */
    push_long(m, r, 0x01C136u);                                      /* 0x01C130 jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C13Cu);                                      /* 0x01C136 jsr $1349a.l */
    if (Gl_01349A(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F18u, 0x7003u);                             /* 0x01C13C */
    wr16(m, r->a[5] - 0x7F1Au, 0x7008u);                             /* 0x01C142 */
    wr16(m, r->a[5] - 0x7F1Cu, 0x7006u);                             /* 0x01C148 */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7004u);                             /* 0x01C14E */
    wr16(m, r->a[5] - 0x7F20u, 0xDD7Du);                             /* 0x01C154 */
    wr8(m, r->a[5] - 0x5CCAu, 0xFu);                                 /* 0x01C15A */
    wr8(m, r->a[5] - 0x5CC8u, 0xFu);                                 /* 0x01C160 */
    wr8(m, r->a[5] - 0x5CD0u, 0u);                                   /* 0x01C166 */
    push_long(m, r, 0x01C170u);                                      /* 0x01C16A jsr $13434.l */
    if (Gl_013434(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C176u);                                      /* 0x01C170 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x01C176 */
    push_long(m, r, 0x01C180u);                                      /* 0x01C17A jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C186u);                                      /* 0x01C180 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C18Cu);                                      /* 0x01C186 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01C18C */
    push_long(m, r, 0x01C196u);                                      /* 0x01C190 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C196:
    r->a[7] += 2u;                                                   /* 0x01C196 */
    r->d[7] = rd32(m, r->a[5] - 0x2954u);                            /* 0x01C198 */
    r->d[6] = 0u;                                                    /* 0x01C19C */
    r->d[5] = 0u;                                                    /* 0x01C19E */

L_01C1A0:
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) >= (int32_t)0x88000u)    /* 0x01C1A0..0x01C1A8 */
        goto L_01C2A2;
    push_long(m, r, 0x01C1B2u);                                      /* 0x01C1AC jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int32_t)r->d[7] >= (int32_t)0x100u)                         /* 0x01C1B2..0x01C1B8 */
        goto L_01C1BE;
    r->d[7] += 4u;                                                   /* 0x01C1BA */
    goto L_01C1CE;                                                   /* 0x01C1BC */

L_01C1BE:
    r->d[7] += 8u;                                                   /* 0x01C1BE */
    if ((int32_t)r->d[7] <= (int32_t)0x1000u)                        /* 0x01C1C0..0x01C1C6 */
        goto L_01C1CE;
    r->d[7] = 0x1000u;                                               /* 0x01C1C8 */

L_01C1CE:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x01C1CE */
    r->d[6] += 2u;                                                   /* 0x01C1D2 */
    if ((int32_t)r->d[6] <= (int32_t)0x400u)                         /* 0x01C1D4..0x01C1DA */
        goto L_01C1E2;
    r->d[6] = 0x400u;                                                /* 0x01C1DC */

L_01C1E2:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x01C1E2 */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) < (int32_t)0x58000u)     /* 0x01C1E6..0x01C1EE */
        goto L_01C21A;
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x01C1F0 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x01C1F8 */
    r->d[0] += 0x40u;                                                /* 0x01C1FC */
    if ((int32_t)r->d[0] <= (int32_t)0xB700u)                        /* 0x01C202..0x01C208 */
        goto L_01C210;
    r->d[0] = 0xB700u;                                               /* 0x01C20A */

L_01C210:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x01C210 */
    push_long(m, r, 0x01C21Au);                                      /* 0x01C214 jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;

L_01C21A:
    if ((int8_t)r->d[5] < 0)                                         /* 0x01C21A..0x01C21C */
        goto L_01C278;
    if (rd32(m, r->a[5] - 0x4724u) != 0u)                            /* 0x01C21E..0x01C222 */
        goto L_01C278;
    push_word(m, r, 1u);                                             /* 0x01C224 */
    push_long(m, r, 0x01C22Eu);                                      /* 0x01C228 jsr $152c.l */
    if (Gl_00152C(m, r) < 0)
        return Gl_0014F2(m, r);

L_01C22E:
    r->a[7] += 2u;                                                   /* 0x01C22E */
    push_long(m, r, 0x1CBBAu);                                       /* 0x01C230 */
    push_word(m, r, 1u);                                             /* 0x01C236 */
    push_long(m, r, 0x01C240u);                                      /* 0x01C23A jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01C240 */
    wr16(m, r->a[5] - 0x4740u, 5u);                                  /* 0x01C242 */
    push_long(m, r, 0x1036Cu);                                       /* 0x01C248 */
    push_word(m, r, 1u);                                             /* 0x01C24E */
    push_long(m, r, 0x01C258u);                                      /* 0x01C252 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01C258 */
    push_long(m, r, 0x74EDCu);                                       /* 0x01C25A */
    push_word(m, r, 1u);                                             /* 0x01C260 */
    push_long(m, r, 0x01C26Au);                                      /* 0x01C264 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01C26A */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0xFFu);            /* 0x01C26C */
    wr16(m, r->a[5] - 0x5CE4u, 0u);                                  /* 0x01C270 */
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x01C274 */

L_01C278:
    push_long(m, r, r->d[7]);                                        /* 0x01C278 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x01C282u);                                      /* 0x01C27C jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C288u);                                      /* 0x01C282 jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C28Eu);                                      /* 0x01C288 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x01C28E movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x01C292 */
    push_long(m, r, 0x01C29Cu);                                      /* 0x01C296 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C29C:
    r->a[7] += 2u;                                                   /* 0x01C29C */
    goto L_01C1A0;                                                   /* 0x01C29E */

L_01C2A2:
    push_long(m, r, 0xA2062u);                                       /* 0x01C2A2 */
    push_word(m, r, 0x11u);                                          /* 0x01C2A8 */
    push_long(m, r, 0x01C2B2u);                                      /* 0x01C2AC jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01C2B2 */
    wr8(m, r->a[5] - 0x473Eu, 0u);                                   /* 0x01C2B4 */
    wr8(m, r->a[5] - 0x46E4u, 0u);                                   /* 0x01C2B8 */
    r->d[5] = 0u;                                                    /* 0x01C2BC */
    r->d[7] = 0x1000u;                                               /* 0x01C2BE */

L_01C2C4:
    push_long(m, r, 0x01C2CAu);                                      /* 0x01C2C4 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int8_t)r->d[5] < 0)                                         /* 0x01C2CA..0x01C2CC */
        goto L_01C2EC;
    r->d[6] -= 0xAu;                                                 /* 0x01C2CE */
    if ((int32_t)r->d[6] > (int32_t)0xFFFFFDC0u)                     /* 0x01C2D4..0x01C2DA */
        goto L_01C2E6;
    r->d[6] = 0xFFFFFDC0u;                                           /* 0x01C2DC */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0xFFu);            /* 0x01C2E2 */

L_01C2E6:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x01C2E6 */
    goto L_01C326;                                                   /* 0x01C2EA */

L_01C2EC:
    r->d[0] = 0x80000u;                                              /* 0x01C2EC */
    r->d[0] -= rd32(m, r->a[5] - 0x2960u);                           /* 0x01C2F2 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5u);                    /* 0x01C2F6 */
    if ((int32_t)r->d[0] <= (int32_t)0xFFFFFDC0u)                    /* 0x01C2F8..0x01C2FE */
        goto L_01C310;
    r->d[6] = r->d[0];                                               /* 0x01C300 */
    if ((int32_t)r->d[6] <= (int32_t)0xFFFFFF40u)                    /* 0x01C302..0x01C308 */
        goto L_01C310;
    r->d[6] = 0xFFFFFF40u;                                           /* 0x01C30A */

L_01C310:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x01C310 */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) >= (int32_t)0x80000u)    /* 0x01C314..0x01C31C */
        goto L_01C326;
    wr32(m, r->a[5] - 0x2960u, 0x80000u);                            /* 0x01C31E */

L_01C326:
    if ((int32_t)r->d[6] >= 0)                                       /* 0x01C326..0x01C328 */
        goto L_01C33A;
    r->d[7] -= 4u;                                                   /* 0x01C32A */
    if ((int32_t)r->d[7] >= (int32_t)0x800u)                         /* 0x01C32C..0x01C332 */
        goto L_01C33A;
    r->d[7] = 0x800u;                                                /* 0x01C334 */

L_01C33A:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x01C33A */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) < (int32_t)0x58000u)     /* 0x01C33E..0x01C346 */
        goto L_01C372;
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x01C348 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x01C350 */
    r->d[0] += 0x40u;                                                /* 0x01C354 */
    if ((int32_t)r->d[0] <= (int32_t)0xB700u)                        /* 0x01C35A..0x01C360 */
        goto L_01C368;
    r->d[0] = 0xB700u;                                               /* 0x01C362 */

L_01C368:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x01C368 */
    push_long(m, r, 0x01C372u);                                      /* 0x01C36C jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;

L_01C372:
    push_long(m, r, r->d[7]);                                        /* 0x01C372 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x01C37Cu);                                      /* 0x01C376 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C382u);                                      /* 0x01C37C jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C388u);                                      /* 0x01C382 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x01C388 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x01C38C */
    push_long(m, r, 0x01C396u);                                      /* 0x01C390 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C396:
    r->a[7] += 2u;                                                   /* 0x01C396 */
    if (rd32(m, r->a[5] - 0x2960u) != 0x80000u)                      /* 0x01C398..0x01C3A0 */
        goto L_01C2C4;
    if ((int16_t)rd16(m, r->a[5] - 0x5CE2u) >= 0)                    /* 0x01C3A4..0x01C3A8 */
        goto L_01C2C4;
    if ((int8_t)rd8(m, r->a[5] - 0x46E4u) >= 0)                      /* 0x01C3AC..0x01C3B0 */
        goto L_01C2C4;
    wr32(m, r->a[5] - 0x2960u, 0u);                                  /* 0x01C3B4 */
    wr32(m, r->a[5] - 0x2950u, 0u);                                  /* 0x01C3B8 */
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x01C3BC */
    wr32(m, r->a[5] - 0x4724u, 0x1CF12u);                            /* 0x01C3C0 */
    wr32(m, r->a[5] - 0x4524u, 0x1D030u);                            /* 0x01C3C8 */
    wr32(m, r->a[5] - 0x4324u, 0x1D056u);                            /* 0x01C3D0 */
    wr32(m, r->a[5] - 0x4124u, 0x1D07Cu);                            /* 0x01C3D8 */
    push_long(m, r, 0x01C3E6u);                                      /* 0x01C3E0 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[5] - 0x46DCu);                            /* 0x01C3E6 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6u);                    /* 0x01C3EA */
    wr32(m, r->a[5] - 0x2964u, r->d[0]);                             /* 0x01C3EC */
    push_long(m, r, r->d[7]);                                        /* 0x01C3F0 movem.l d7, -(a7) */
    push_long(m, r, 0x01C3FAu);                                      /* 0x01C3F4 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C400u);                                      /* 0x01C3FA jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x01C400 */
    wr32(m, r->a[5] - 0x2954u, r->d[0]);                             /* 0x01C402 */
    r->d[0] = 0u - r->d[0];                                          /* 0x01C406 */
    wr32(m, r->a[5] - 0x294Cu, r->d[0]);                             /* 0x01C408 */
    push_long(m, r, 0x01C412u);                                      /* 0x01C40C jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[7] = rd32(m, r->a[7]);                                      /* 0x01C412 movem.l (a7)+, d7 */
    r->a[7] += 4u;
    push_word(m, r, 1u);                                             /* 0x01C416 */
    push_long(m, r, 0x01C420u);                                      /* 0x01C41A jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C420:
    r->a[7] += 2u;                                                   /* 0x01C420 */

L_01C422:
    push_long(m, r, 0x01C428u);                                      /* 0x01C422 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[7] -= 4u;                                                   /* 0x01C428 */
    if ((int32_t)r->d[7] >= (int32_t)0x800u)                         /* 0x01C42A..0x01C430 */
        goto L_01C438;
    r->d[7] = 0x800u;                                                /* 0x01C432 */

L_01C438:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x01C438 */
    push_long(m, r, r->d[7]);                                        /* 0x01C43C movem.l d7, -(a7) */
    push_long(m, r, 0x01C446u);                                      /* 0x01C440 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C44Cu);                                      /* 0x01C446 jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C452u);                                      /* 0x01C44C jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[7] = rd32(m, r->a[7]);                                      /* 0x01C452 movem.l (a7)+, d7 */
    r->a[7] += 4u;
    push_word(m, r, 1u);                                             /* 0x01C456 */
    push_long(m, r, 0x01C460u);                                      /* 0x01C45A jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C460:
    r->a[7] += 2u;                                                   /* 0x01C460 */
    if (rd32(m, r->a[5] - 0x4708u) != 0x1D4D8u)                      /* 0x01C462..0x01C46A */
        goto L_01C422;
    wr32(m, r->a[5] - 0x2960u, 0u);                                  /* 0x01C46C */
    wr32(m, r->a[5] - 0x2950u, 0u);                                  /* 0x01C470 */
    wr16(m, r->a[5] - 0x7F18u, 0x700Bu);                             /* 0x01C474 */
    wr16(m, r->a[5] - 0x7F1Au, 0x7008u);                             /* 0x01C47A */
    wr16(m, r->a[5] - 0x7F1Cu, 0x7002u);                             /* 0x01C480 */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7005u);                             /* 0x01C486 */
    wr16(m, r->a[5] - 0x7F20u, 0x47ADu);                             /* 0x01C48C */
    wr32(m, r->a[5] - 0x4524u, 0x1D598u);                            /* 0x01C492 */
    wr32(m, r->a[5] - 0x4124u, 0x1DA50u);                            /* 0x01C49A */
    wr32(m, r->a[5] - 0x4324u, 0x1DC8Eu);                            /* 0x01C4A2 */
    push_long(m, r, 0x01C4B0u);                                      /* 0x01C4AA jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x01C4B0 */
    push_long(m, r, 0x01C4BAu);                                      /* 0x01C4B4 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C4C0u);                                      /* 0x01C4BA jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C4C6u);                                      /* 0x01C4C0 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01C4C6 */
    push_long(m, r, 0x01C4D0u);                                      /* 0x01C4CA jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C4D0:
    r->a[7] += 2u;                                                   /* 0x01C4D0 */
    push_long(m, r, 0xA20C4u);                                       /* 0x01C4D2 */
    push_word(m, r, 0xBu);                                           /* 0x01C4D8 */
    push_long(m, r, 0x01C4E2u);                                      /* 0x01C4DC jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01C4E2 */
    push_long(m, r, 0xA20D4u);                                       /* 0x01C4E4 */
    push_word(m, r, 0xBu);                                           /* 0x01C4EA */
    push_long(m, r, 0x01C4F4u);                                      /* 0x01C4EE jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01C4F4 */

L_01C4F6:
    push_long(m, r, 0x01C4FCu);                                      /* 0x01C4F6 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + 0x800u); /* 0x01C4FC */
    push_long(m, r, 0x01C50Au);                                      /* 0x01C504 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C510u);                                      /* 0x01C50A jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C516u);                                      /* 0x01C510 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01C516 */
    push_long(m, r, 0x01C520u);                                      /* 0x01C51A jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C520:
    r->a[7] += 2u;                                                   /* 0x01C520 */
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x3A0000u)    /* 0x01C522..0x01C52A */
        goto L_01C4F6;
    r->d[6] = 0u;                                                    /* 0x01C52C */

L_01C52E:
    push_long(m, r, 0x01C534u);                                      /* 0x01C52E jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) >= (int32_t)0x10000u)    /* 0x01C534..0x01C53C */
        goto L_01C550;
    r->d[6] += 4u;                                                   /* 0x01C53E */
    if ((int32_t)r->d[6] <= (int32_t)0x200u)                         /* 0x01C540..0x01C546 */
        goto L_01C562;
    r->d[6] = 0x200u;                                                /* 0x01C548 */
    goto L_01C562;                                                   /* 0x01C54E */

L_01C550:
    r->d[0] = 0x1A000u;                                              /* 0x01C550 */
    r->d[0] -= rd32(m, r->a[5] - 0x2960u);                           /* 0x01C556 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6u);                    /* 0x01C55A */
    if ((int32_t)r->d[0] >= (int32_t)r->d[6])                        /* 0x01C55C..0x01C55E */
        goto L_01C562;
    r->d[6] = r->d[0];                                               /* 0x01C560 */

L_01C562:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x01C562 */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) <= (int32_t)0x18000u)    /* 0x01C566..0x01C56E */
        goto L_01C578;
    wr32(m, r->a[5] - 0x2960u, 0x18000u);                            /* 0x01C570 */

L_01C578:
    push_long(m, r, r->d[6]);                                        /* 0x01C578 movem.l d6, -(a7) */
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + 0x800u); /* 0x01C57C */
    push_long(m, r, 0x01C58Au);                                      /* 0x01C584 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C590u);                                      /* 0x01C58A jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C596u);                                      /* 0x01C590 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x01C596 movem.l (a7)+, d6 */
    r->a[7] += 4u;
    push_word(m, r, 1u);                                             /* 0x01C59A */
    push_long(m, r, 0x01C5A4u);                                      /* 0x01C59E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C5A4:
    r->a[7] += 2u;                                                   /* 0x01C5A4 */
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x508000u)    /* 0x01C5A6..0x01C5AE */
        goto L_01C52E;
    r->d[6] = 0u;                                                    /* 0x01C5B2 */
    r->a[4] = r->a[5] - 0x4124u;                                     /* 0x01C5B4 */
    wr32(m, r->a[4], 0x1DA88u);                                      /* 0x01C5B8 */
    wr32(m, r->a[4] + 0x48u, 0x1DBA0u);                              /* 0x01C5BE */
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x01C5C6 */
    wr16(m, r->a[4] + 0x18u, 0u);                                    /* 0x01C5CA */
    wr16(m, r->a[4] + 0x1Au, 0xFFC0u);                               /* 0x01C5CE */
    wr32(m, r->a[4] + 0x38u, 0u);                                    /* 0x01C5D4 */
    r->a[4] = r->a[5] - 0x4324u;                                     /* 0x01C5D8 */
    wr32(m, r->a[4], 0x1DCC6u);                                      /* 0x01C5DC */
    wr32(m, r->a[4] + 0x48u, 0x1DD6Eu);                              /* 0x01C5E2 */
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x01C5EA */
    wr16(m, r->a[4] + 0x18u, 0u);                                    /* 0x01C5EE */
    wr16(m, r->a[4] + 0x1Au, 0xFFC0u);                               /* 0x01C5F2 */
    wr32(m, r->a[4] + 0x38u, 0u);                                    /* 0x01C5F8 */
    r->a[4] = r->a[5] - 0x4724u;                                     /* 0x01C5FC */
    wr32(m, r->a[4], 0x1DDDEu);                                      /* 0x01C600 */
    wr32(m, r->a[4] + 0x48u, 0x1DE7Au);                              /* 0x01C606 */

L_01C60E:
    push_long(m, r, 0x01C614u);                                      /* 0x01C60E jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) <= (int32_t)0xC000u)     /* 0x01C614..0x01C61C */
        goto L_01C634;
    r->d[6] += 0xFFFFFFF7u;                                          /* 0x01C61E */
    if ((int32_t)r->d[6] >= (int32_t)0xFFFFFC00u)                    /* 0x01C624..0x01C62A */
        goto L_01C646;
    r->d[6] = 0xFFFFFC00u;                                           /* 0x01C62C */
    goto L_01C646;                                                   /* 0x01C632 */

L_01C634:
    r->d[0] = 0x3000u;                                               /* 0x01C634 */
    r->d[0] -= rd32(m, r->a[5] - 0x2960u);                           /* 0x01C63A */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5u);                    /* 0x01C63E */
    if ((int32_t)r->d[0] <= (int32_t)r->d[6])                        /* 0x01C640..0x01C642 */
        goto L_01C646;
    r->d[6] = r->d[0];                                               /* 0x01C644 */

L_01C646:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x01C646 */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) >= (int32_t)0x4000u)     /* 0x01C64A..0x01C652 */
        goto L_01C65C;
    wr32(m, r->a[5] - 0x2960u, 0x4000u);                             /* 0x01C654 */

L_01C65C:
    push_long(m, r, r->d[6]);                                        /* 0x01C65C movem.l d6, -(a7) */
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + 0x800u); /* 0x01C660 */
    push_long(m, r, 0x01C66Eu);                                      /* 0x01C668 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C674u);                                      /* 0x01C66E jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C67Au);                                      /* 0x01C674 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x01C67A movem.l (a7)+, d6 */
    r->a[7] += 4u;
    push_word(m, r, 1u);                                             /* 0x01C67E */
    push_long(m, r, 0x01C688u);                                      /* 0x01C682 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C688:
    r->a[7] += 2u;                                                   /* 0x01C688 */
    if (rd32(m, r->a[5] - 0x2960u) != 0x4000u)                       /* 0x01C68A..0x01C692 */
        goto L_01C60E;
    r->d[6] = 0u;                                                    /* 0x01C696 */

L_01C698:
    push_long(m, r, 0x01C69Eu);                                      /* 0x01C698 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) >= (int32_t)0x6000u)     /* 0x01C69E..0x01C6A6 */
        goto L_01C6BA;
    r->d[6] += 1u;                                                   /* 0x01C6A8 */
    if ((int32_t)r->d[6] <= (int32_t)0x200u)                         /* 0x01C6AA..0x01C6B0 */
        goto L_01C6CC;
    r->d[6] = 0x200u;                                                /* 0x01C6B2 */
    goto L_01C6CC;                                                   /* 0x01C6B8 */

L_01C6BA:
    r->d[0] = 0x8400u;                                               /* 0x01C6BA */
    r->d[0] -= rd32(m, r->a[5] - 0x2960u);                           /* 0x01C6C0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4u);                    /* 0x01C6C4 */
    if ((int32_t)r->d[0] >= (int32_t)r->d[6])                        /* 0x01C6C6..0x01C6C8 */
        goto L_01C6CC;
    r->d[6] = r->d[0];                                               /* 0x01C6CA */

L_01C6CC:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x01C6CC */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) <= (int32_t)0x8000u)     /* 0x01C6D0..0x01C6D8 */
        goto L_01C6E2;
    wr32(m, r->a[5] - 0x2960u, 0x8000u);                             /* 0x01C6DA */

L_01C6E2:
    push_long(m, r, r->d[6]);                                        /* 0x01C6E2 movem.l d6, -(a7) */
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + 0x800u); /* 0x01C6E6 */
    push_long(m, r, 0x01C6F4u);                                      /* 0x01C6EE jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C6FAu);                                      /* 0x01C6F4 jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C700u);                                      /* 0x01C6FA jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x01C700 movem.l (a7)+, d6 */
    r->a[7] += 4u;
    push_word(m, r, 1u);                                             /* 0x01C704 */
    push_long(m, r, 0x01C70Eu);                                      /* 0x01C708 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C70E:
    r->a[7] += 2u;                                                   /* 0x01C70E */
    if (rd32(m, r->a[5] - 0x2964u) < 0x69D800u)                      /* 0x01C710..0x01C718 */
        goto L_01C698;
    r->d[1] = 0x71D800u;                                             /* 0x01C71C */
    r->d[3] = 9u;                                                    /* 0x01C722 */
    push_long(m, r, 0x01C72Au);                                      /* 0x01C724 jsr $3a590.l */
    if (Gl_03A590(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F18u, 0x7006u);                             /* 0x01C72A */
    wr16(m, r->a[5] - 0x7F1Au, 0x7008u);                             /* 0x01C730 */
    wr16(m, r->a[5] - 0x7F1Cu, 0x7002u);                             /* 0x01C736 */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7005u);                             /* 0x01C73C */
    wr16(m, r->a[5] - 0x7F20u, 0x47ADu);                             /* 0x01C742 */
    wr32(m, r->a[5] - 0x4124u, 0x1DBB4u);                            /* 0x01C748 */
    r->d[6] = 0u;                                                    /* 0x01C750 */
    r->d[7] = 0x800u;                                                /* 0x01C752 */
    r->d[5] = 0u;                                                    /* 0x01C758 */

L_01C75A:
    push_long(m, r, 0x01C760u);                                      /* 0x01C75A jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) <= (int32_t)0x2000u)     /* 0x01C760..0x01C768 */
        goto L_01C780;
    r->d[6] += 0xFFFFFFFEu;                                          /* 0x01C76A */
    if ((int32_t)r->d[6] >= (int32_t)0xFFFFFF00u)                    /* 0x01C770..0x01C776 */
        goto L_01C792;
    r->d[6] = 0xFFFFFF00u;                                           /* 0x01C778 */
    goto L_01C792;                                                   /* 0x01C77E */

L_01C780:
    r->d[0] = 0xFFFFF800u;                                           /* 0x01C780 */
    r->d[0] -= rd32(m, r->a[5] - 0x2960u);                           /* 0x01C786 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5u);                    /* 0x01C78A */
    if ((int32_t)r->d[0] <= (int32_t)r->d[6])                        /* 0x01C78C..0x01C78E */
        goto L_01C792;
    r->d[6] = r->d[0];                                               /* 0x01C790 */

L_01C792:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x01C792 */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) >= 0)                    /* 0x01C796 */
        goto L_01C7B4;
    wr32(m, r->a[5] - 0x2960u, 0u);                                  /* 0x01C798 */
    if ((uint8_t)r->d[5] != 0u)                                      /* 0x01C79C..0x01C79E */
        goto L_01C7B4;
    push_long(m, r, 0x1CB7Cu);                                       /* 0x01C7A0 */
    push_word(m, r, 1u);                                             /* 0x01C7A6 */
    push_long(m, r, 0x01C7B0u);                                      /* 0x01C7AA jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01C7B0 */
    r->d[5] = 0xFFFFFFFFu;                                           /* 0x01C7B2 */

L_01C7B4:
    if (rd32(m, r->a[5] - 0x2964u) < 0x719800u)                      /* 0x01C7B4..0x01C7BC */
        goto L_01C7D2;
    r->d[0] = 0x71E800u;                                             /* 0x01C7BE */
    r->d[0] -= rd32(m, r->a[5] - 0x2964u);                           /* 0x01C7C4 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6u);                    /* 0x01C7C8 */
    if ((int32_t)r->d[0] >= (int32_t)r->d[7])                        /* 0x01C7CA..0x01C7CC */
        goto L_01C7E2;
    r->d[7] = r->d[0];                                               /* 0x01C7CE */
    goto L_01C7E2;                                                   /* 0x01C7D0 */

L_01C7D2:
    r->d[7] -= 5u;                                                   /* 0x01C7D2 */
    if ((int32_t)r->d[7] >= (int32_t)0x100u)                         /* 0x01C7D4..0x01C7DA */
        goto L_01C7E2;
    r->d[7] = 0x100u;                                                /* 0x01C7DC */

L_01C7E2:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x01C7E2 */
    if (rd32(m, r->a[5] - 0x2964u) <= 0x71D800u)                     /* 0x01C7E6..0x01C7EE */
        goto L_01C7F8;
    wr32(m, r->a[5] - 0x2964u, 0x71D800u);                           /* 0x01C7F0 */

L_01C7F8:
    push_long(m, r, r->d[7]);                                        /* 0x01C7F8 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x01C802u);                                      /* 0x01C7FC jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C808u);                                      /* 0x01C802 jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C80Eu);                                      /* 0x01C808 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x01C80E movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x01C812 */
    push_long(m, r, 0x01C81Cu);                                      /* 0x01C816 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C81C:
    r->a[7] += 2u;                                                   /* 0x01C81C */
    if (rd32(m, r->a[5] - 0x2964u) != 0x71D800u)                     /* 0x01C81E..0x01C826 */
        goto L_01C75A;
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x01C82A */
    wr16(m, r->a[5] - 0x5CE4u, 0u);                                  /* 0x01C82E */
    wr8(m, r->a[5] - 0x473Eu, 0xFFu);                                /* 0x01C832 */
    r->d[0] = 0u;                                                    /* 0x01C836 */
    r->d[1] = r->d[0];                                               /* 0x01C838 */
    r->d[2] = r->d[0];                                               /* 0x01C83A */
    r->d[4] = r->d[0];                                               /* 0x01C83C */
    r->d[3] = 5u;                                                    /* 0x01C83E */
    push_long(m, r, 0x01C846u);                                      /* 0x01C840 jsr $3a42e.l */
    if (Gl_03A42E(m, r) < 0)
        return -1;
    push_long(m, r, 0x1C9EAu);                                       /* 0x01C846 */
    push_word(m, r, 1u);                                             /* 0x01C84C */
    push_long(m, r, 0x01C856u);                                      /* 0x01C850 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01C856 */

L_01C858:
    push_long(m, r, 0x01C85Eu);                                      /* 0x01C858 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C864u);                                      /* 0x01C85E jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C86Au);                                      /* 0x01C864 jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C870u);                                      /* 0x01C86A jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01C870 */
    push_long(m, r, 0x01C87Au);                                      /* 0x01C874 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C87A:
    r->a[7] += 2u;                                                   /* 0x01C87A */
    if (rd32(m, r->a[5] - 0x4724u) != 0x201D2u)                      /* 0x01C87C..0x01C884 */
        goto L_01C858;
    wr16(m, r->a[5] - 0x7F20u, 0xDDDDu);                             /* 0x01C886 */
    r->d[6] = 0u;                                                    /* 0x01C88C */

L_01C88E:
    push_long(m, r, 0x01C894u);                                      /* 0x01C88E jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[6] += 0x10u;                                                /* 0x01C894 */
    if ((int32_t)r->d[6] <= (int32_t)0x800u)                         /* 0x01C89A..0x01C8A0 */
        goto L_01C8A8;
    r->d[6] = 0x800u;                                                /* 0x01C8A2 */

L_01C8A8:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x01C8A8 */
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x01C8AC */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x01C8B4 */
    r->d[0] -= 0x40u;                                                /* 0x01C8B8 */
    if ((int32_t)r->d[0] >= (int32_t)0xA000u)                        /* 0x01C8BE..0x01C8C4 */
        goto L_01C8CC;
    r->d[0] = 0xA000u;                                               /* 0x01C8C6 */

L_01C8CC:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x01C8CC */
    push_long(m, r, 0x01C8D6u);                                      /* 0x01C8D0 jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, r->d[6]);                                        /* 0x01C8D6 movem.l d6, -(a7) */
    push_long(m, r, 0x01C8E0u);                                      /* 0x01C8DA jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C8E6u);                                      /* 0x01C8E0 jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C8ECu);                                      /* 0x01C8E6 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x01C8EC movem.l (a7)+, d6 */
    r->a[7] += 4u;
    push_word(m, r, 1u);                                             /* 0x01C8F0 */
    push_long(m, r, 0x01C8FAu);                                      /* 0x01C8F4 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C8FA:
    r->a[7] += 2u;                                                   /* 0x01C8FA */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) < (int32_t)0x10000u)     /* 0x01C8FC..0x01C904 */
        goto L_01C88E;
    wr16(m, r->a[5] - 0x7F18u, 0x7006u);                             /* 0x01C906 */
    wr16(m, r->a[5] - 0x7F1Au, 0x5004u);                             /* 0x01C90C */
    wr16(m, r->a[5] - 0x7F1Cu, 0x700Au);                             /* 0x01C912 */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7008u);                             /* 0x01C918 */
    wr16(m, r->a[5] - 0x7F20u, 0xDDDDu);                             /* 0x01C91E */
    wr32(m, r->a[5] - 0x2960u, 0u);                                  /* 0x01C924 */
    push_long(m, r, 0x1CB14u);                                       /* 0x01C928 */
    push_word(m, r, 1u);                                             /* 0x01C92E */
    push_long(m, r, 0x01C938u);                                      /* 0x01C932 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01C938 */
    r->d[5] = 0u;                                                    /* 0x01C93A */

L_01C93C:
    push_long(m, r, 0x01C942u);                                      /* 0x01C93C jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[6] += 0x10u;                                                /* 0x01C942 */
    if ((int32_t)r->d[6] <= (int32_t)0x800u)                         /* 0x01C948..0x01C94E */
        goto L_01C956;
    r->d[6] = 0x800u;                                                /* 0x01C950 */

L_01C956:
    wr32(m, r->a[5] - 0x2950u, r->d[6]);                             /* 0x01C956 */
    push_long(m, r, r->d[6]);                                        /* 0x01C95A movem.l d5-d6, -(a7) */
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x01C964u);                                      /* 0x01C95E jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C96Au);                                      /* 0x01C964 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C970u);                                      /* 0x01C96A jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x01C970 movem.l (a7)+, d5-d6 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_word(m, r, 1u);                                             /* 0x01C974 */
    push_long(m, r, 0x01C97Eu);                                      /* 0x01C978 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C97E:
    r->a[7] += 2u;                                                   /* 0x01C97E */
    if ((uint8_t)r->d[5] != 0u)                                      /* 0x01C980..0x01C982 */
        goto L_01C992;
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) == 0u)                  /* 0x01C984..0x01C988 */
        goto L_01C992;
    push_long(m, r, 0x01C990u);                                      /* 0x01C98A jsr $5a90.l */
    if (Gl_005A90(m, r) < 0)
        return -1;
    r->d[5] = 0xFFFFFFFFu;                                           /* 0x01C990 */

L_01C992:
    if ((int16_t)rd16(m, r->a[5] - 0x5CE4u) >= 0)                    /* 0x01C992..0x01C996 */
        goto L_01C93C;
    if ((int8_t)rd8(m, r->a[5] - 0x5D1Cu) >= 0)                      /* 0x01C998..0x01C99C */
        goto L_01C93C;
    push_long(m, r, 0x20394u);                                       /* 0x01C99E */
    push_word(m, r, 1u);                                             /* 0x01C9A4 */
    push_long(m, r, 0x01C9AEu);                                      /* 0x01C9A8 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01C9AE */

L_01C9B0:
    push_long(m, r, 0x01C9B6u);                                      /* 0x01C9B0 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C9BCu);                                      /* 0x01C9B6 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C9C2u);                                      /* 0x01C9BC jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x01C9C8u);                                      /* 0x01C9C2 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01C9C8 */
    push_long(m, r, 0x01C9D2u);                                      /* 0x01C9CC jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01C9D2:
    r->a[7] += 2u;                                                   /* 0x01C9D2 */
    r->d[0] = rd32(m, r->a[5] - 0x4724u);                            /* 0x01C9D4 */
    r->d[0] |= rd32(m, r->a[5] - 0x4524u);                           /* 0x01C9D8 */
    r->d[0] |= rd32(m, r->a[5] - 0x4324u);                           /* 0x01C9DC */
    r->d[0] |= rd32(m, r->a[5] - 0x4124u);                           /* 0x01C9E0 */
    if (r->d[0] != 0u)                                               /* 0x01C9E4 */
        goto L_01C9B0;
    goto L_02071A;                                                   /* 0x01C9E6 */

    /* Stage 6 setup. */
L_02071A:
    push_word(m, r, 1u);                                             /* 0x02071A */
    push_long(m, r, 0x020724u);                                      /* 0x02071E jsr $152c.l */
    if (Gl_00152C(m, r) < 0)
        return Gl_0014F2(m, r);

L_020724:
    r->a[7] += 2u;                                                   /* 0x020724 */
    wr16(m, r->a[5] - 0x5CEEu, 6u);                                  /* 0x020726 */
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x02072C */
    wr16(m, r->a[5] - 0x5CE4u, 0u);                                  /* 0x020730 */
    push_long(m, r, 0x02073Au);                                      /* 0x020734 jsr $1349a.l */
    if (Gl_01349A(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F18u, 0x500Bu);                             /* 0x02073A */
    wr16(m, r->a[5] - 0x7F1Au, 0x5002u);                             /* 0x020740 */
    wr16(m, r->a[5] - 0x7F1Cu, 0x5008u);                             /* 0x020746 */
    wr16(m, r->a[5] - 0x7F1Eu, 0x5005u);                             /* 0x02074C */
    wr16(m, r->a[5] - 0x7F20u, 0xDDDDu);                             /* 0x020752 */
    wr8(m, r->a[5] - 0x5CCCu, 0xFu);                                 /* 0x020758 */
    wr8(m, r->a[5] - 0x5CCAu, 0xFu);                                 /* 0x02075E */
    wr8(m, r->a[5] - 0x5CC8u, 0xFu);                                 /* 0x020764 */
    wr8(m, r->a[5] - 0x5CD0u, 0u);                                   /* 0x02076A */
    push_long(m, r, 0x020774u);                                      /* 0x02076E jsr $13454.l */
    if (Gl_013454(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x020774 */
    wr32(m, r->a[5] - 0x3D1Cu, 0xA000u);                             /* 0x02077C */
    push_long(m, r, 0x02078Au);                                      /* 0x020784 jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, 0x020790u);                                      /* 0x02078A jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    push_long(m, r, 0x020796u);                                      /* 0x020790 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x02079Cu);                                      /* 0x020796 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x0207A2u);                                      /* 0x02079C jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x0207A2 */
    push_long(m, r, 0x0207ACu);                                      /* 0x0207A6 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_0207AC:
    r->a[7] += 2u;                                                   /* 0x0207AC */
    r->d[1] = 0x1Eu;                                                 /* 0x0207AE */
    r->a[0] = 0x136CEu;                                              /* 0x0207B0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0x2804u));                /* 0x0207B6 */
    push_long(m, r, 0x0207BEu);                                      /* 0x0207BA jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(0x2B84u));                /* 0x0207BE */
    push_long(m, r, 0x0207C6u);                                      /* 0x0207C2 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x4724u, 0x21384u);                            /* 0x0207C6 */
    wr32(m, r->a[5] - 0x4524u, 0u);                                  /* 0x0207CE */
    wr32(m, r->a[5] - 0x4324u, 0u);                                  /* 0x0207D2 */
    wr32(m, r->a[5] - 0x4124u, 0u);                                  /* 0x0207D6 */
    push_long(m, r, 0x212ACu);                                       /* 0x0207DA */
    push_word(m, r, 1u);                                             /* 0x0207E0 */
    push_long(m, r, 0x0207EAu);                                      /* 0x0207E4 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0207EA */
    wr32(m, r->a[5] - 0x2950u, 0x800u);                              /* 0x0207EC */
    wr32(m, r->a[5] - 0x2954u, 0u);                                  /* 0x0207F4 */
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x0207F8 */
    r->d[0] = 0xFFFA0000u;                                           /* 0x0207FC */
    wr32(m, r->a[5] - 0x2960u, r->d[0]);                             /* 0x020802 */
    wr32(m, r->a[5] - 0x2940u, r->d[0]);                             /* 0x020806 */
    r->d[6] = 0u;                                                    /* 0x02080A */

L_02080C:
    push_long(m, r, 0x020812u);                                      /* 0x02080C jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[5] - 0x2950u);                            /* 0x020812 */
    if ((int32_t)r->d[0] <= (int32_t)0x400u)                         /* 0x020816..0x02081C */
        goto L_020832;
    r->d[0] -= 0x10u;                                                /* 0x02081E */
    if ((int32_t)r->d[0] >= (int32_t)0x400u)                         /* 0x020824..0x02082A */
        goto L_02085E;
    r->d[0] = 0x400u;                                                /* 0x02082C */

L_020832:
    if (rd32(m, r->a[5] - 0x4324u) != 0u)                            /* 0x020832..0x020836 */
        goto L_020852;
    wr32(m, r->a[5] - 0x4324u, 0x21384u);                            /* 0x020838 */
    push_long(m, r, 0x20FCAu);                                       /* 0x020840 */
    push_word(m, r, 1u);                                             /* 0x020846 */
    push_long(m, r, 0x020850u);                                      /* 0x02084A jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x020850 */

L_020852:
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) < (int32_t)0xFFFC0000u)  /* 0x020852..0x02085A */
        goto L_02085E;
    r->d[0] -= 2u;                                                   /* 0x02085C */

L_02085E:
    wr32(m, r->a[5] - 0x2950u, r->d[0]);                             /* 0x02085E */
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[0]); /* 0x020862 */
    push_long(m, r, 0x02086Cu);                                      /* 0x020866 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x020872u);                                      /* 0x02086C jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x020878u);                                      /* 0x020872 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x020878 */
    push_long(m, r, 0x020882u);                                      /* 0x02087C jsr $14f2.l */
    return Gl_0014F2(m, r);

L_020882:
    r->a[7] += 2u;                                                   /* 0x020882 */
    r->d[0] = rd32(m, r->a[5] - 0x4724u);                            /* 0x020884 */
    r->d[0] |= rd32(m, r->a[5] - 0x4524u);                           /* 0x020888 */
    r->d[0] |= rd32(m, r->a[5] - 0x4124u);                           /* 0x02088C */
    if (r->d[0] != 0u)                                               /* 0x020890 */
        goto L_02080C;
    push_long(m, r, 0x3D68Eu);                                       /* 0x020894 */
    push_word(m, r, 1u);                                             /* 0x02089A */
    push_long(m, r, 0x0208A4u);                                      /* 0x02089E jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0208A4 */
    push_long(m, r, 0xA2698u);                                       /* 0x0208A6 */
    push_word(m, r, 0xCu);                                           /* 0x0208AC */
    push_long(m, r, 0x0208B6u);                                      /* 0x0208B0 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0208B6 */
    push_long(m, r, 0xA22A4u);                                       /* 0x0208B8 */
    push_word(m, r, 0xBu);                                           /* 0x0208BE */
    push_long(m, r, 0x0208C8u);                                      /* 0x0208C2 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0208C8 */
    push_long(m, r, 0xA2634u);                                       /* 0x0208CA */
    push_word(m, r, 0xBu);                                           /* 0x0208D0 */
    push_long(m, r, 0x0208DAu);                                      /* 0x0208D4 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0208DA */
    wr16(m, r->a[5] - 0x4740u, 6u);                                  /* 0x0208DC */
    push_long(m, r, 0x1036Cu);                                       /* 0x0208E2 */
    push_word(m, r, 1u);                                             /* 0x0208E8 */
    push_long(m, r, 0x0208F2u);                                      /* 0x0208EC jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0208F2 */
    push_long(m, r, 0x2266Au);                                       /* 0x0208F4 */
    push_word(m, r, 1u);                                             /* 0x0208FA */
    push_long(m, r, 0x020904u);                                      /* 0x0208FE jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x020904 */
    push_long(m, r, 0x02090Cu);                                      /* 0x020906 jsr $9f25c.l */
    if (sub_09F25C(m, r) < 0)
        return -1;
    wr8(m, r->a[5] - 0x473Eu, 0u);                                   /* 0x02090C */
    wr8(m, r->a[5] - 0x7F17u, 0xBu);                                 /* 0x020910 */
    wr8(m, r->a[5] - 0x7F1Bu, 8u);                                   /* 0x020916 */
    wr8(m, r->a[5] - 0x7F1Du, 5u);                                   /* 0x02091C */
    wr8(m, r->a[5] - 0x7F19u, 2u);                                   /* 0x020922 */
    wr16(m, r->a[5] - 0x7F20u, 0xDDDDu);                             /* 0x020928 */
    push_long(m, r, 0x21A0Eu);                                       /* 0x02092E */
    push_word(m, r, 1u);                                             /* 0x020934 */
    push_long(m, r, 0x02093Eu);                                      /* 0x020938 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x02093E */
    wr32(m, r->a[5] - 0x4124u, 0x218C8u);                            /* 0x020940 */
    push_long(m, r, 0x21BD0u);                                       /* 0x020948 */
    push_word(m, r, 1u);                                             /* 0x02094E */
    push_long(m, r, 0x020958u);                                      /* 0x020952 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x020958 */
    wr32(m, r->a[5] - 0x4524u, 0x21AE0u);                            /* 0x02095A */
    push_long(m, r, 0x21D5Au);                                       /* 0x020962 */
    push_word(m, r, 1u);                                             /* 0x020968 */
    push_long(m, r, 0x020972u);                                      /* 0x02096C jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x020972 */
    wr32(m, r->a[5] - 0x4724u, 0x21C5Au);                            /* 0x020974 */
    r->d[7] = 0u;                                                    /* 0x02097C */
    r->d[6] = rd32(m, r->a[5] - 0x2950u);                            /* 0x02097E */

L_020982:
    push_long(m, r, 0x020988u);                                      /* 0x020982 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x020988 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x02098C */
    r->d[0] += 0x40u;                                                /* 0x020990 */
    if ((int32_t)r->d[0] <= (int32_t)0xBF00u)                        /* 0x020996..0x02099C */
        goto L_0209A4;
    r->d[0] = 0xBF00u;                                               /* 0x02099E */

L_0209A4:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x0209A4 */
    push_long(m, r, 0x0209AEu);                                      /* 0x0209A8 jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[5] - 0x2960u);                            /* 0x0209AE */
    if (r->d[0] == 0u)                                               /* 0x0209B2 */
        goto L_0209D8;
    if ((int32_t)r->d[0] < (int32_t)0xFFFC0000u)                     /* 0x0209B4..0x0209BA */
        goto L_0209C8;
    r->d[6] -= 2u;                                                   /* 0x0209BC */
    if ((int32_t)r->d[6] >= (int32_t)0x40u)                          /* 0x0209BE..0x0209C4 */
        goto L_0209C8;
    r->d[6] = 0x40u;                                                 /* 0x0209C6 */

L_0209C8:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x0209C8 */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) < 0)                     /* 0x0209CC */
        goto L_0209D8;
    wr32(m, r->a[5] - 0x2960u, 0u);                                  /* 0x0209CE */
    wr16(m, r->a[5] - 0x7F20u, 0x47ADu);                             /* 0x0209D2 */

L_0209D8:
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) >= (int32_t)0x9C000u)    /* 0x0209D8..0x0209E0 */
        goto L_020A06;
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x80000u)     /* 0x0209E2..0x0209EA */
        goto L_0209FE;
    r->d[7] -= 1u;                                                   /* 0x0209EC */
    if ((int32_t)r->d[7] >= (int32_t)0xA0u)                          /* 0x0209EE..0x0209F4 */
        goto L_020A14;
    r->d[7] = 0xA0u;                                                 /* 0x0209F6 */
    goto L_020A14;                                                   /* 0x0209FC */

L_0209FE:
    r->d[0] = 0xC0u;                                                 /* 0x0209FE */
    goto L_020A0C;                                                   /* 0x020A04 */

L_020A06:
    r->d[0] = 0x140u;                                                /* 0x020A06 */

L_020A0C:
    r->d[7] += 1u;                                                   /* 0x020A0C */
    if ((int32_t)r->d[7] <= (int32_t)r->d[0])                        /* 0x020A0E..0x020A10 */
        goto L_020A14;
    r->d[7] = r->d[0];                                               /* 0x020A12 */

L_020A14:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x020A14 */
    push_long(m, r, r->d[7]);                                        /* 0x020A18 movem.l d6-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x020A22u);                                      /* 0x020A1C jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x020A28u);                                      /* 0x020A22 jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x020A2Eu);                                      /* 0x020A28 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x020A2E movem.l (a7)+, d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_word(m, r, 1u);                                             /* 0x020A32 */
    push_long(m, r, 0x020A3Cu);                                      /* 0x020A36 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_020A3C:
    r->a[7] += 2u;                                                   /* 0x020A3C */
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0xB8000u)     /* 0x020A3E..0x020A46 */
        goto L_020982;
    r->d[7] = rd32(m, r->a[5] - 0x2954u);                            /* 0x020A4A */
    r->d[6] = rd32(m, r->a[5] - 0x2950u);                            /* 0x020A4E */

L_020A52:
    push_long(m, r, 0x020A58u);                                      /* 0x020A52 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) >= (int32_t)0x37000u)    /* 0x020A58..0x020A60 */
        goto L_020A74;
    r->d[6] += 2u;                                                   /* 0x020A62 */
    if ((int32_t)r->d[6] <= (int32_t)0x180u)                         /* 0x020A64..0x020A6A */
        goto L_020A90;
    r->d[6] = 0x180u;                                                /* 0x020A6C */
    goto L_020A90;                                                   /* 0x020A72 */

L_020A74:
    r->d[7] -= 1u;                                                   /* 0x020A74 */
    if ((int32_t)r->d[7] >= (int32_t)0xC0u)                          /* 0x020A76..0x020A7C */
        goto L_020A84;
    r->d[7] = 0xC0u;                                                 /* 0x020A7E */

L_020A84:
    r->d[6] -= 2u;                                                   /* 0x020A84 */
    if ((int32_t)r->d[6] >= (int32_t)0x40u)                          /* 0x020A86..0x020A8C */
        goto L_020A90;
    r->d[6] = 0x40u;                                                 /* 0x020A8E */

L_020A90:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x020A90 */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) <= (int32_t)0x40000u)    /* 0x020A94..0x020A9C */
        goto L_020AA6;
    wr32(m, r->a[5] - 0x2960u, 0x40000u);                            /* 0x020A9E */

L_020AA6:
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) <= (int32_t)0x1F000u)    /* 0x020AA6..0x020AAE */
        goto L_020AEC;
    if (rd32(m, r->a[5] - 0x4124u) == 0x21E26u)                      /* 0x020AB0..0x020AB8 */
        goto L_020AEC;
    push_long(m, r, 0x21EB0u);                                       /* 0x020ABA */
    push_word(m, r, 1u);                                             /* 0x020AC0 */
    push_long(m, r, 0x020ACAu);                                      /* 0x020AC4 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x020ACA */
    wr32(m, r->a[5] - 0x4124u, 0x21DE4u);                            /* 0x020ACC */
    wr8(m, r->a[5] - 0x7F1Bu, 0xBu);                                 /* 0x020AD4 */
    wr8(m, r->a[5] - 0x7F1Du, 8u);                                   /* 0x020ADA */
    wr8(m, r->a[5] - 0x7F17u, 5u);                                   /* 0x020AE0 */
    wr16(m, r->a[5] - 0x7F20u, 0x7ADDu);                             /* 0x020AE6 */

L_020AEC:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x020AEC */
    push_long(m, r, r->d[7]);                                        /* 0x020AF0 movem.l d6-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x020AFAu);                                      /* 0x020AF4 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x020B00u);                                      /* 0x020AFA jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x020B06u);                                      /* 0x020B00 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x020B06 movem.l (a7)+, d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_word(m, r, 1u);                                             /* 0x020B0A */
    push_long(m, r, 0x020B14u);                                      /* 0x020B0E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_020B14:
    r->a[7] += 2u;                                                   /* 0x020B14 */
    if (rd32(m, r->a[5] - 0x2960u) != 0x40000u)                      /* 0x020B16..0x020B1E */
        goto L_020A52;
    push_long(m, r, 0x20F82u);                                       /* 0x020B22 */
    push_word(m, r, 1u);                                             /* 0x020B28 */
    push_long(m, r, 0x020B32u);                                      /* 0x020B2C jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x020B32 */
    r->d[7] = 0xC0u;                                                 /* 0x020B34 */
    r->d[5] = 0u;                                                    /* 0x020B3A */

L_020B3C:
    push_long(m, r, 0x020B42u);                                      /* 0x020B3C jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int8_t)r->d[5] < 0)                                         /* 0x020B42..0x020B44 */
        goto L_020B8C;
    if (rd32(m, r->a[5] - 0x4108u) != 0x21EA4u)                      /* 0x020B46..0x020B4E */
        goto L_020B8C;
    wr32(m, r->a[5] - 0x4524u, 0x21F24u);                            /* 0x020B50 */
    push_long(m, r, 0x22164u);                                       /* 0x020B58 */
    push_word(m, r, 1u);                                             /* 0x020B5E */
    push_long(m, r, 0x020B68u);                                      /* 0x020B62 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x020B68 */
    wr32(m, r->a[5] - 0x4724u, 0x22090u);                            /* 0x020B6A */
    r->d[5] = 0xFFFFFFFFu;                                           /* 0x020B72 */
    wr8(m, r->a[5] - 0x7F17u, 0xBu);                                 /* 0x020B74 */
    wr8(m, r->a[5] - 0x7F1Bu, 8u);                                   /* 0x020B7A */
    wr8(m, r->a[5] - 0x7F1Du, 5u);                                   /* 0x020B80 */
    wr16(m, r->a[5] - 0x7F20u, 0x47ADu);                             /* 0x020B86 */

L_020B8C:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x020B8C */
    push_long(m, r, r->d[7]);                                        /* 0x020B90 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x020B9Au);                                      /* 0x020B94 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x020BA0u);                                      /* 0x020B9A jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x020BA6u);                                      /* 0x020BA0 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x020BA6 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x020BAA */
    push_long(m, r, 0x020BB4u);                                      /* 0x020BAE jsr $14f2.l */
    return Gl_0014F2(m, r);

L_020BB4:
    r->a[7] += 2u;                                                   /* 0x020BB4 */
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x17DA1Eu)    /* 0x020BB6..0x020BBE */
        goto L_020B3C;
    r->d[7] = 0xC0u;                                                 /* 0x020BC2 */
    r->d[6] = 0u;                                                    /* 0x020BC8 */
    r->d[5] = 0u;                                                    /* 0x020BCA */

L_020BCC:
    push_long(m, r, 0x020BD2u);                                      /* 0x020BCC jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) >= (int32_t)0x5C000u)    /* 0x020BD2..0x020BDA */
        goto L_020BEE;
    r->d[6] += 2u;                                                   /* 0x020BDC */
    if ((int32_t)r->d[6] <= (int32_t)0x100u)                         /* 0x020BDE..0x020BE4 */
        goto L_020BFA;
    r->d[6] = 0x100u;                                                /* 0x020BE6 */
    goto L_020BFA;                                                   /* 0x020BEC */

L_020BEE:
    r->d[6] -= 2u;                                                   /* 0x020BEE */
    if ((int32_t)r->d[6] >= (int32_t)0x40u)                          /* 0x020BF0..0x020BF6 */
        goto L_020BFA;
    r->d[6] = 0x40u;                                                 /* 0x020BF8 */

L_020BFA:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x020BFA */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) <= (int32_t)0x60000u)    /* 0x020BFE..0x020C06 */
        goto L_020C10;
    wr32(m, r->a[5] - 0x2960u, 0x60000u);                            /* 0x020C08 */

L_020C10:
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) >= (int32_t)0x5C000u)    /* 0x020C10..0x020C18 */
        goto L_020C2A;
    r->d[7] += 2u;                                                   /* 0x020C1A */
    r->d[0] = 0x100u;                                                /* 0x020C1C */
    if ((int32_t)r->d[7] <= (int32_t)r->d[0])                        /* 0x020C22..0x020C24 */
        goto L_020C38;
    r->d[7] = r->d[0];                                               /* 0x020C26 */
    goto L_020C38;                                                   /* 0x020C28 */

L_020C2A:
    r->d[7] -= 1u;                                                   /* 0x020C2A */
    r->d[0] = 0xC0u;                                                 /* 0x020C2C */
    if ((int32_t)r->d[7] >= (int32_t)r->d[0])                        /* 0x020C32..0x020C34 */
        goto L_020C38;
    r->d[7] = r->d[0];                                               /* 0x020C36 */

L_020C38:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x020C38 */
    push_long(m, r, r->d[7]);                                        /* 0x020C3C movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x020C46u);                                      /* 0x020C40 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x020C4Cu);                                      /* 0x020C46 jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x020C52u);                                      /* 0x020C4C jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x020C52 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x020C56 */
    push_long(m, r, 0x020C60u);                                      /* 0x020C5A jsr $14f2.l */
    return Gl_0014F2(m, r);

L_020C60:
    r->a[7] += 2u;                                                   /* 0x020C60 */
    if (rd32(m, r->a[5] - 0x4124u) == 0x221DEu)                      /* 0x020C62..0x020C6A */
        goto L_020CA8;
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) < (int32_t)0x4F000u)     /* 0x020C6C..0x020C74 */
        goto L_020CA8;
    push_long(m, r, 0x22258u);                                       /* 0x020C76 */
    push_word(m, r, 1u);                                             /* 0x020C7C */
    push_long(m, r, 0x020C86u);                                      /* 0x020C80 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x020C86 */
    wr32(m, r->a[5] - 0x4124u, 0x2218Cu);                            /* 0x020C88 */
    wr8(m, r->a[5] - 0x7F1Bu, 0xBu);                                 /* 0x020C90 */
    wr8(m, r->a[5] - 0x7F1Du, 8u);                                   /* 0x020C96 */
    wr8(m, r->a[5] - 0x7F17u, 5u);                                   /* 0x020C9C */
    wr16(m, r->a[5] - 0x7F20u, 0x47DDu);                             /* 0x020CA2 */

L_020CA8:
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) < (int32_t)0x60000u)     /* 0x020CA8..0x020CB0 */
        goto L_020BCC;
    r->d[7] = rd32(m, r->a[5] - 0x2954u);                            /* 0x020CB4 */
    r->d[5] = 0u;                                                    /* 0x020CB8 */
    r->d[6] = rd32(m, r->a[5] - 0x2964u);                            /* 0x020CBA */
    r->d[6] += 0x24000u;                                             /* 0x020CBE */

L_020CC4:
    push_long(m, r, 0x020CCAu);                                      /* 0x020CC4 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x204000u)    /* 0x020CCA..0x020CD2 */
        goto L_020CE4;
    r->d[7] += 1u;                                                   /* 0x020CD4 */
    r->d[0] = 0x100u;                                                /* 0x020CD6 */
    if ((int32_t)r->d[7] <= (int32_t)r->d[0])                        /* 0x020CDC..0x020CDE */
        goto L_020CF8;
    r->d[7] = r->d[0];                                               /* 0x020CE0 */
    goto L_020CF8;                                                   /* 0x020CE2 */

L_020CE4:
    if ((int32_t)r->d[6] > (int32_t)rd32(m, r->a[5] - 0x2964u))      /* 0x020CE4..0x020CE8 */
        goto L_020CF8;
    r->d[7] -= 1u;                                                   /* 0x020CEA */
    r->d[0] = 0x80u;                                                 /* 0x020CEC */
    if ((int32_t)r->d[7] >= (int32_t)r->d[0])                        /* 0x020CF2..0x020CF4 */
        goto L_020CF8;
    r->d[7] = r->d[0];                                               /* 0x020CF6 */

L_020CF8:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x020CF8 */
    push_long(m, r, r->d[7]);                                        /* 0x020CFC movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x020D06u);                                      /* 0x020D00 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x020D0Cu);                                      /* 0x020D06 jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x020D12u);                                      /* 0x020D0C jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x020D12 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x020D16 */
    push_long(m, r, 0x020D20u);                                      /* 0x020D1A jsr $14f2.l */
    return Gl_0014F2(m, r);

L_020D20:
    r->a[7] += 2u;                                                   /* 0x020D20 */
    if ((int8_t)r->d[5] < 0)                                         /* 0x020D22..0x020D24 */
        goto L_020D52;
    if (rd32(m, r->a[5] - 0x4108u) != 0x2224Cu)                      /* 0x020D26..0x020D2E */
        goto L_020D52;
    wr32(m, r->a[5] - 0x4524u, 0x222DEu);                            /* 0x020D30 */
    r->d[5] = 0xFFFFFFFFu;                                           /* 0x020D38 */
    wr8(m, r->a[5] - 0x7F1Du, 0xBu);                                 /* 0x020D3A */
    wr8(m, r->a[5] - 0x7F17u, 8u);                                   /* 0x020D40 */
    wr8(m, r->a[5] - 0x7F1Bu, 5u);                                   /* 0x020D46 */
    wr16(m, r->a[5] - 0x7F20u, 0x4ADDu);                             /* 0x020D4C */

L_020D52:
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x220000u)    /* 0x020D52..0x020D5A */
        goto L_020CC4;
    r->d[7] = rd32(m, r->a[5] - 0x2954u);                            /* 0x020D5E */
    r->d[6] = 0u;                                                    /* 0x020D62 */

L_020D64:
    push_long(m, r, 0x020D6Au);                                      /* 0x020D64 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[6] += 2u;                                                   /* 0x020D6A */
    if ((int32_t)r->d[6] <= (int32_t)0x100u)                         /* 0x020D6C..0x020D72 */
        goto L_020D7A;
    r->d[6] = 0x100u;                                                /* 0x020D74 */

L_020D7A:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x020D7A */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) <= (int32_t)0x84000u)    /* 0x020D7E..0x020D86 */
        goto L_020D90;
    wr32(m, r->a[5] - 0x2960u, 0x84000u);                            /* 0x020D88 */

L_020D90:
    r->d[7] += 1u;                                                   /* 0x020D90 */
    if ((int32_t)r->d[7] <= (int32_t)0x100u)                         /* 0x020D92..0x020D98 */
        goto L_020DA0;
    r->d[7] = 0x100u;                                                /* 0x020D9A */

L_020DA0:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x020DA0 */
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x020DA4 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x020DA8 */
    r->d[0] -= 0x40u;                                                /* 0x020DAC */
    if ((int32_t)r->d[0] >= (int32_t)0x9800u)                        /* 0x020DB2..0x020DB8 */
        goto L_020DC0;
    r->d[0] = 0x9800u;                                               /* 0x020DBA */

L_020DC0:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x020DC0 */
    push_long(m, r, 0x020DCAu);                                      /* 0x020DC4 jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, r->d[7]);                                        /* 0x020DCA movem.l d6-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x020DD4u);                                      /* 0x020DCE jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x020DDAu);                                      /* 0x020DD4 jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x020DE0u);                                      /* 0x020DDA jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x020DE0 movem.l (a7)+, d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_word(m, r, 1u);                                             /* 0x020DE4 */
    push_long(m, r, 0x020DEEu);                                      /* 0x020DE8 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_020DEE:
    r->a[7] += 2u;                                                   /* 0x020DEE */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) < (int32_t)0x74000u)     /* 0x020DF0..0x020DF8 */
        goto L_020D64;
    push_long(m, r, 0x20F50u);                                       /* 0x020DFC */
    push_word(m, r, 1u);                                             /* 0x020E02 */
    push_long(m, r, 0x020E0Cu);                                      /* 0x020E06 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x020E0C */
    push_long(m, r, 0x22586u);                                       /* 0x020E0E */
    push_word(m, r, 1u);                                             /* 0x020E14 */
    push_long(m, r, 0x020E1Eu);                                      /* 0x020E18 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x020E1E */
    wr32(m, r->a[5] - 0x4724u, 0x223D0u);                            /* 0x020E20 */
    wr8(m, r->a[5] - 0x7F17u, 0xBu);                                 /* 0x020E28 */
    wr8(m, r->a[5] - 0x7F1Bu, 8u);                                   /* 0x020E2E */
    wr8(m, r->a[5] - 0x7F19u, 5u);                                   /* 0x020E34 */
    wr8(m, r->a[5] - 0x7F1Du, 2u);                                   /* 0x020E3A */
    wr16(m, r->a[5] - 0x7F20u, 0x7DDDu);                             /* 0x020E40 */
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x020E46 */
    r->d[7] = rd32(m, r->a[5] - 0x2954u);                            /* 0x020E4A */
    r->d[6] = rd32(m, r->a[5] - 0x2950u);                            /* 0x020E4E */

L_020E52:
    push_long(m, r, 0x020E58u);                                      /* 0x020E52 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2954u, r->d[7]);                             /* 0x020E58 */
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x020E5C */
    wr32(m, r->a[5] - 0x2950u, r->d[6]);                             /* 0x020E60 */
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x020E64 */
    push_long(m, r, r->d[7]);                                        /* 0x020E68 movem.l d6-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x020E72u);                                      /* 0x020E6C jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x020E78u);                                      /* 0x020E72 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x020E7Eu);                                      /* 0x020E78 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x020E7E movem.l (a7)+, d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_word(m, r, 1u);                                             /* 0x020E82 */
    push_long(m, r, 0x020E8Cu);                                      /* 0x020E86 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_020E8C:
    r->a[7] += 2u;                                                   /* 0x020E8C */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) < (int32_t)0x84000u)     /* 0x020E8E..0x020E96 */
        goto L_020E52;
    r->d[0] = 0u;                                                    /* 0x020E98 */
    r->d[1] = r->d[0];                                               /* 0x020E9A */
    r->d[2] = r->d[0];                                               /* 0x020E9C */
    r->d[4] = r->d[0];                                               /* 0x020E9E */
    r->d[3] = 6u;                                                    /* 0x020EA0 */
    push_long(m, r, 0x020EA8u);                                      /* 0x020EA2 jsr $3a42e.l */
    if (Gl_03A42E(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x020EA8 */
    push_long(m, r, 0x020EB2u);                                      /* 0x020EAC jsr $14f2.l */
    return Gl_0014F2(m, r);

L_020EB2:
    r->a[7] += 2u;                                                   /* 0x020EB2 */
    wr8(m, r->a[5] - 0x473Eu, 0xFFu);                                /* 0x020EB4 */
    wr32(m, r->a[5] - 0x4524u, 0u);                                  /* 0x020EB8 */
    wr32(m, r->a[5] - 0x4324u, 0u);                                  /* 0x020EBC */
    wr32(m, r->a[5] - 0x4124u, 0u);                                  /* 0x020EC0 */
    wr8(m, r->a[5] - 0x44F4u, 0u);                                   /* 0x020EC4 */
    wr8(m, r->a[5] - 0x42F4u, 0u);                                   /* 0x020EC8 */
    wr8(m, r->a[5] - 0x40F4u, 0u);                                   /* 0x020ECC */
    r->d[7] = 0x100u;                                                /* 0x020ED0 */
    wr32(m, r->a[5] - 0x2960u, 0u);                                  /* 0x020ED6 */

L_020EDA:
    push_long(m, r, 0x020EE0u);                                      /* 0x020EDA jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) >= (int32_t)0x1F000u)    /* 0x020EE0..0x020EE8 */
        goto L_020EEC;
    goto L_020EF8;                                                   /* 0x020EEA */

L_020EEC:
    r->d[7] -= 1u;                                                   /* 0x020EEC */
    if ((int32_t)r->d[7] >= (int32_t)0x40u)                          /* 0x020EEE..0x020EF4 */
        goto L_020EF8;
    r->d[7] = 0x40u;                                                 /* 0x020EF6 */

L_020EF8:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x020EF8 */
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) <= (int32_t)0x27000u)    /* 0x020EFC..0x020F04 */
        goto L_020F0E;
    wr32(m, r->a[5] - 0x2964u, 0x27000u);                            /* 0x020F06 */

L_020F0E:
    push_long(m, r, r->d[7]);                                        /* 0x020F0E movem.l d6-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x020F18u);                                      /* 0x020F12 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x020F1Eu);                                      /* 0x020F18 jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x020F24u);                                      /* 0x020F1E jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x020F24 movem.l (a7)+, d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_word(m, r, 1u);                                             /* 0x020F28 */
    push_long(m, r, 0x020F32u);                                      /* 0x020F2C jsr $14f2.l */
    return Gl_0014F2(m, r);

L_020F32:
    r->a[7] += 2u;                                                   /* 0x020F32 */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) == 0u)                  /* 0x020F34..0x020F38 */
        goto L_020EDA;
    if ((int8_t)rd8(m, r->a[5] - 0x5D1Cu) >= 0)                      /* 0x020F3A..0x020F3E */
        goto L_020EDA;
    wr8(m, r->a[5] - 0x473Eu, 0u);                                   /* 0x020F40 */
    push_long(m, r, 0x020F4Au);                                      /* 0x020F44 jsr $5a90.l */
    if (Gl_005A90(m, r) < 0)
        return -1;
    goto L_022B8C;                                                   /* 0x020F4A */

    /* Stage 7 setup. */
L_022B8C:
    push_long(m, r, 0x022B92u);                                      /* 0x022B8C jsr $1349a.l */
    if (Gl_01349A(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F18u, 0x5005u);                             /* 0x022B92 */
    wr16(m, r->a[5] - 0x7F1Au, 0x500Bu);                             /* 0x022B98 */
    wr16(m, r->a[5] - 0x7F1Cu, 0x5002u);                             /* 0x022B9E */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7008u);                             /* 0x022BA4 */
    wr16(m, r->a[5] - 0x7F20u, 0xD7DDu);                             /* 0x022BAA */
    wr8(m, r->a[5] - 0x5CCCu, 0xFu);                                 /* 0x022BB0 */
    wr8(m, r->a[5] - 0x5CCAu, 0xFu);                                 /* 0x022BB6 */
    wr8(m, r->a[5] - 0x5CC8u, 0xFu);                                 /* 0x022BBC */
    wr8(m, r->a[5] - 0x5CD0u, 0u);                                   /* 0x022BC2 */
    push_long(m, r, 0x022BCCu);                                      /* 0x022BC6 jsr $13454.l */
    if (Gl_013454(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x022BCC */
    wr32(m, r->a[5] - 0x3D1Cu, 0x9800u);                             /* 0x022BD4 */
    push_long(m, r, 0x022BE2u);                                      /* 0x022BDC jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x022BE2 */
    wr32(m, r->a[5] - 0x2960u, 0u);                                  /* 0x022BE6 */
    wr32(m, r->a[5] - 0x292Au, 0x3000000u);                          /* 0x022BEA */
    push_long(m, r, 0x022BF8u);                                      /* 0x022BF2 jsr $2e3ac.l */
    if (Gl_02E3AC(m, r) < 0)
        return -1;
    push_long(m, r, 0x22C40u);                                       /* 0x022BF8 */
    push_word(m, r, 1u);                                             /* 0x022BFE */
    push_long(m, r, 0x022C08u);                                      /* 0x022C02 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x022C08 */

L_022C0A:
    push_long(m, r, 0x022C10u);                                      /* 0x022C0A jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0x27000u);                            /* 0x022C10 */
    push_long(m, r, 0x022C1Eu);                                      /* 0x022C18 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x022C24u);                                      /* 0x022C1E jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x022C2Au);                                      /* 0x022C24 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x022C2A */
    push_long(m, r, 0x022C34u);                                      /* 0x022C2E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_022C34:
    r->a[7] += 2u;                                                   /* 0x022C34 */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE2u) == 0u)                  /* 0x022C36..0x022C3A */
        goto L_022C0A;
    goto L_022E40;                                                   /* 0x022C3C */

L_022E40:
    r->d[5] = 0u;                                                    /* 0x022E40 */
    r->d[7] = 0u;                                                    /* 0x022E42 */
    if ((int16_t)rd16(m, r->a[5] - 0x5CE4u) >= 0)                    /* 0x022E44..0x022E48 */
        goto L_022E50;
    r->d[6] = set_word(r->d[6], (uint16_t)(0x10Du));                 /* 0x022E4A */
    goto L_022E54;                                                   /* 0x022E4E */

L_022E50:
    r->d[6] = set_word(r->d[6], (uint16_t)(0x95u));                  /* 0x022E50 */

L_022E54:
    push_long(m, r, 0x022E5Au);                                      /* 0x022E54 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int8_t)rd8(m, r->a[5] - 0x5D1Cu) >= 0)                      /* 0x022E5A..0x022E5E */
        goto L_022ED0;
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) >= (int32_t)0x59800u)    /* 0x022E62..0x022E6A */
        goto L_022EAA;
    if ((int16_t)r->d[6] >= 0)                                       /* 0x022E6C..0x022E6E */
        goto L_022E82;
    r->d[7] += 5u;                                                   /* 0x022E70 */
    if ((int32_t)r->d[7] <= (int32_t)0x500u)                         /* 0x022E72..0x022E78 */
        goto L_022EBA;
    r->d[7] = 0x500u;                                                /* 0x022E7A */
    goto L_022EBA;                                                   /* 0x022E80 */

L_022E82:
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));           /* 0x022E82 */
    if ((uint16_t)r->d[6] != 0u)                                     /* 0x022E84 */
        goto L_022E98;
    push_long(m, r, 0x23818u);                                       /* 0x022E86 */
    push_word(m, r, 1u);                                             /* 0x022E8C */
    push_long(m, r, 0x022E96u);                                      /* 0x022E90 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x022E96 */

L_022E98:
    r->d[7] += 1u;                                                   /* 0x022E98 */
    if ((int32_t)r->d[7] <= (int32_t)0xC0u)                          /* 0x022E9A..0x022EA0 */
        goto L_022EBA;
    r->d[7] = 0xC0u;                                                 /* 0x022EA2 */
    goto L_022EBA;                                                   /* 0x022EA8 */

L_022EAA:
    r->d[7] -= 0x10u;                                                /* 0x022EAA */
    if ((int32_t)r->d[7] >= (int32_t)0x60u)                          /* 0x022EB0..0x022EB6 */
        goto L_022EBA;
    r->d[7] = 0x60u;                                                 /* 0x022EB8 */

L_022EBA:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x022EBA */
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) <= (int32_t)0x66000u)    /* 0x022EBE..0x022EC6 */
        goto L_022ED0;
    wr32(m, r->a[5] - 0x2964u, 0x66000u);                            /* 0x022EC8 */

L_022ED0:
    push_long(m, r, r->d[7]);                                        /* 0x022ED0 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x022EDAu);                                      /* 0x022ED4 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x022EE0u);                                      /* 0x022EDA jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x022EE6u);                                      /* 0x022EE0 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x022EE6 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x022EEA */
    push_long(m, r, 0x022EF4u);                                      /* 0x022EEE jsr $14f2.l */
    return Gl_0014F2(m, r);

L_022EF4:
    r->a[7] += 2u;                                                   /* 0x022EF4 */
    if ((int8_t)r->d[5] < 0)                                         /* 0x022EF6..0x022EF8 */
        goto L_022F2C;
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x48000u)     /* 0x022EFA..0x022F02 */
        goto L_022F2C;
    wr16(m, r->a[5] - 0x4740u, 7u);                                  /* 0x022F04 */
    push_long(m, r, 0x1036Cu);                                       /* 0x022F0A */
    push_word(m, r, 1u);                                             /* 0x022F10 */
    push_long(m, r, 0x022F1Au);                                      /* 0x022F14 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x022F1A */
    push_long(m, r, r->d[7]);                                        /* 0x022F1C movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x022F24u);                                      /* 0x022F20 jsr $23e3c(pc) */
    if (sub_023E3C(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x022F24 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0xFFu);            /* 0x022F28 */

L_022F2C:
    if (rd32(m, r->a[5] - 0x2964u) != 0x66000u)                      /* 0x022F2C..0x022F34 */
        goto L_022E54;
    push_word(m, r, 1u);                                             /* 0x022F38 */
    push_long(m, r, 0x022F42u);                                      /* 0x022F3C jsr $152c.l */
    if (Gl_00152C(m, r) < 0)
        return Gl_0014F2(m, r);

L_022F42:
    r->a[7] += 2u;                                                   /* 0x022F42 */
    wr16(m, r->a[5] - 0x5CEEu, 7u);                                  /* 0x022F44 */
    push_long(m, r, 0x3D68Eu);                                       /* 0x022F4A */
    push_word(m, r, 1u);                                             /* 0x022F50 */
    push_long(m, r, 0x022F5Au);                                      /* 0x022F54 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x022F5A */
    wr16(m, r->a[5] - 0x4740u, 7u);                                  /* 0x022F5C */
    push_long(m, r, 0x1036Cu);                                       /* 0x022F62 */
    push_word(m, r, 1u);                                             /* 0x022F68 */
    push_long(m, r, 0x022F72u);                                      /* 0x022F6C jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x022F72 */
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x022F74 */
    wr16(m, r->a[5] - 0x5CE4u, 0u);                                  /* 0x022F78 */
    r->d[6] = 0u;                                                    /* 0x022F7C */
    r->d[5] = 0u;                                                    /* 0x022F7E */

L_022F80:
    push_long(m, r, 0x022F86u);                                      /* 0x022F80 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[6] += 0xCu;                                                 /* 0x022F86 */
    if ((int32_t)r->d[6] <= (int32_t)0x600u)                         /* 0x022F8C..0x022F92 */
        goto L_022F9A;
    r->d[6] = 0x600u;                                                /* 0x022F94 */

L_022F9A:
    wr32(m, r->a[5] - 0x2960u, rd32(m, r->a[5] - 0x2960u) + r->d[6]); /* 0x022F9A */
    wr32(m, r->a[5] - 0x4714u, rd32(m, r->a[5] - 0x4714u) - r->d[6]); /* 0x022F9E */
    if ((int32_t)rd32(m, r->a[5] - 0x2960u) < (int32_t)0x8000u)      /* 0x022FA2..0x022FAA */
        goto L_023000;
    r->d[0] = rd32(m, r->a[5] - 0x292Au);                            /* 0x022FAC */
    if (r->d[0] == 0u)                                               /* 0x022FB0 */
        goto L_023000;
    if ((int32_t)r->d[0] >= (int32_t)0x3820000u)                     /* 0x022FB2..0x022FB8 */
        goto L_022FD0;
    r->d[5] += 0xA00u;                                               /* 0x022FBA */
    if ((int32_t)r->d[5] <= (int32_t)0x30000u)                       /* 0x022FC0..0x022FC6 */
        goto L_022FE4;
    r->d[5] = 0x30000u;                                              /* 0x022FC8 */
    goto L_022FE4;                                                   /* 0x022FCE */

L_022FD0:
    r->d[5] -= 0x900u;                                               /* 0x022FD0 */
    if ((int32_t)r->d[5] >= (int32_t)0x1000u)                        /* 0x022FD6..0x022FDC */
        goto L_022FE4;
    r->d[5] = 0x1000u;                                               /* 0x022FDE */

L_022FE4:
    wr32(m, r->a[5] - 0x292Au, rd32(m, r->a[5] - 0x292Au) + r->d[5]); /* 0x022FE4 */
    r->d[0] = 9u;                                                    /* 0x022FE8 */
    r->d[1] = r->d[5];                                               /* 0x022FEA */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> (r->d[0] & 63u));       /* 0x022FEC */
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) - r->d[1]); /* 0x022FEE */
    if ((int32_t)rd32(m, r->a[5] - 0x292Au) < (int32_t)0x4000000u)   /* 0x022FF2..0x022FFA */
        goto L_023000;
    wr32(m, r->a[5] - 0x292Au, 0u);                                  /* 0x022FFC */

L_023000:
    push_long(m, r, 0x023006u);                                      /* 0x023000 jsr $2e3ac.l */
    if (Gl_02E3AC(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x023006 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x02300E */
    r->d[0] -= 0x40u;                                                /* 0x023012 */
    if ((int32_t)r->d[0] >= (int32_t)0x7000u)                        /* 0x023018..0x02301E */
        goto L_023026;
    r->d[0] = 0x7000u;                                               /* 0x023020 */

L_023026:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x023026 */
    push_long(m, r, 0x023030u);                                      /* 0x02302A jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, r->d[7]);                                        /* 0x023030 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x02303Au);                                      /* 0x023034 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x023040u);                                      /* 0x02303A jsr $28cda.l */
    if (Gl_028CDA(m, r) < 0)
        return -1;
    push_long(m, r, 0x023046u);                                      /* 0x023040 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x023046 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x02304A */
    push_long(m, r, 0x023054u);                                      /* 0x02304E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_023054:
    r->a[7] += 2u;                                                   /* 0x023054 */
    if (rd32(m, r->a[5] - 0x292Au) != 0u)                            /* 0x023056..0x02305A */
        goto L_022F80;
    r->d[0] = 0u;                                                    /* 0x02305E */
    wr32(m, r->a[5] - 0x2964u, r->d[0]);                             /* 0x023060 */
    wr32(m, r->a[5] - 0x2954u, r->d[0]);                             /* 0x023064 */
    wr32(m, r->a[5] - 0x2960u, r->d[0]);                             /* 0x023068 */
    wr32(m, r->a[5] - 0x2950u, r->d[0]);                             /* 0x02306C */
    wr16(m, r->a[5] - 0x5CE2u, 1u);                                  /* 0x023070 */
    push_long(m, r, 0xA27AAu);                                       /* 0x023076 */
    push_word(m, r, 0x11u);                                          /* 0x02307C */
    push_long(m, r, 0x023086u);                                      /* 0x023080 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x023086 */
    wr32(m, r->a[5] - 0x4324u, 0x23E88u);                            /* 0x023088 */
    wr32(m, r->a[5] - 0x4308u, 0u);                                  /* 0x023090 */
    r->d[7] = r->d[5];                                               /* 0x023094 */
    r->d[7] = 0u - r->d[7];                                          /* 0x023096 */
    r->d[7] = (uint32_t)((int32_t)r->d[7] >> 6u);                    /* 0x023098 */
    r->d[5] = 0u;                                                    /* 0x02309A */

L_02309C:
    push_long(m, r, 0x0230A2u);                                      /* 0x02309C jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) >= (int32_t)0x50000u)    /* 0x0230A2..0x0230AA */
        goto L_0230C2;
    r->d[7] += 0x1Bu;                                                /* 0x0230AC */
    if ((int32_t)r->d[7] <= (int32_t)0x200u)                         /* 0x0230B2..0x0230B8 */
        goto L_0230D8;
    r->d[7] = 0x200u;                                                /* 0x0230BA */
    goto L_0230D8;                                                   /* 0x0230C0 */

L_0230C2:
    r->d[0] = r->d[7];                                               /* 0x0230C2 */
    r->d[1] = 8u;                                                    /* 0x0230C4 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[1] & 63u));       /* 0x0230C6 */
    r->d[7] += r->d[0];                                              /* 0x0230C8 */
    if ((int32_t)r->d[7] <= (int32_t)0x1800u)                        /* 0x0230CA..0x0230D0 */
        goto L_0230D8;
    r->d[7] = 0x1800u;                                               /* 0x0230D2 */

L_0230D8:
    if ((int32_t)r->d[7] < (int32_t)0x200u)                          /* 0x0230D8..0x0230DE */
        goto L_02311A;
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) <= (int32_t)0x58000u)    /* 0x0230E0..0x0230E8 */
        goto L_0230F2;
    r->d[1] = 0xB700u;                                               /* 0x0230EA */
    goto L_0230F8;                                                   /* 0x0230F0 */

L_0230F2:
    r->d[1] = 0x8E00u;                                               /* 0x0230F2 */

L_0230F8:
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x0230F8 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x023100 */
    r->d[0] += 0x40u;                                                /* 0x023104 */
    if ((int32_t)r->d[0] <= (int32_t)r->d[1])                        /* 0x02310A..0x02310C */
        goto L_023110;
    r->d[0] = r->d[1];                                               /* 0x02310E */

L_023110:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x023110 */
    push_long(m, r, 0x02311Au);                                      /* 0x023114 jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;

L_02311A:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x02311A */
    push_long(m, r, r->d[7]);                                        /* 0x02311E movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x023128u);                                      /* 0x023122 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x02312Eu);                                      /* 0x023128 jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x023134u);                                      /* 0x02312E jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x023134 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    if ((int8_t)r->d[5] < 0)                                         /* 0x023138..0x02313A */
        goto L_02315A;
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x88000u)     /* 0x02313C..0x023144 */
        goto L_02315A;
    push_long(m, r, 0x23948u);                                       /* 0x023146 */
    push_word(m, r, 1u);                                             /* 0x02314C */
    push_long(m, r, 0x023156u);                                      /* 0x023150 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x023156 */
    r->d[5] = 0xFFFFFFFFu;                                           /* 0x023158 */

L_02315A:
    push_word(m, r, 1u);                                             /* 0x02315A */
    push_long(m, r, 0x023164u);                                      /* 0x02315E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_023164:
    r->a[7] += 2u;                                                   /* 0x023164 */
    if (rd32(m, r->a[5] - 0x4308u) != 0x241ACu)                      /* 0x023166..0x02316E */
        goto L_02309C;
    push_long(m, r, 0x23832u);                                       /* 0x023172 */
    push_word(m, r, 1u);                                             /* 0x023178 */
    push_long(m, r, 0x023182u);                                      /* 0x02317C jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x023182 */
    push_long(m, r, 0xA280Eu);                                       /* 0x023184 */
    push_word(m, r, 0xBu);                                           /* 0x02318A */
    push_long(m, r, 0x023194u);                                      /* 0x02318E jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x023194 */
    wr16(m, r->a[5] - 0x7F18u, 0x7002u);                             /* 0x023196 */
    wr16(m, r->a[5] - 0x7F1Au, 0x700Bu);                             /* 0x02319C */
    wr16(m, r->a[5] - 0x7F1Cu, 0x7008u);                             /* 0x0231A2 */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7005u);                             /* 0x0231A8 */
    wr16(m, r->a[5] - 0x7F20u, 0xD7ADu);                             /* 0x0231AE */
    wr32(m, r->a[5] - 0x4524u, 0x24372u);                            /* 0x0231B4 */
    wr32(m, r->a[5] - 0x4724u, 0x24404u);                            /* 0x0231BC */
    wr32(m, r->a[5] - 0x4124u, 0x24292u);                            /* 0x0231C4 */
    wr32(m, r->a[5] - 0x4108u, 0u);                                  /* 0x0231CC */
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x0231D0 */
    r->d[7] = rd32(m, r->a[5] - 0x2954u);                            /* 0x0231D4 */

L_0231D8:
    push_long(m, r, 0x0231DEu);                                      /* 0x0231D8 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[0] = 0x180u;                                                /* 0x0231DE */
    if (r->d[7] == r->d[0])                                          /* 0x0231E4..0x0231E6 */
        goto L_02320C;
    r->d[0] -= r->d[7];                                              /* 0x0231E8 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6u);                    /* 0x0231EA */
    r->d[1] = r->d[0];                                               /* 0x0231EC */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 3u);                    /* 0x0231EE */
    r->d[0] -= r->d[1];                                              /* 0x0231F0 */
    if ((int32_t)r->d[0] <= (int32_t)0xFFFFFFF0u)                    /* 0x0231F2..0x0231F8 */
        goto L_0231FC;
    r->d[0] = 0xFFFFFFF0u;                                           /* 0x0231FA */

L_0231FC:
    r->d[7] += r->d[0];                                              /* 0x0231FC */
    if ((int32_t)r->d[7] >= (int32_t)0x180u)                         /* 0x0231FE..0x023204 */
        goto L_02320C;
    r->d[7] = 0x180u;                                                /* 0x023206 */

L_02320C:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x02320C */
    push_long(m, r, r->d[7]);                                        /* 0x023210 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x02321Au);                                      /* 0x023214 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x023220u);                                      /* 0x02321A jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x023226u);                                      /* 0x023220 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x023226 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x02322A */
    push_long(m, r, 0x023234u);                                      /* 0x02322E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_023234:
    r->a[7] += 2u;                                                   /* 0x023234 */
    if (rd32(m, r->a[5] - 0x4108u) != 0x2433Cu)                      /* 0x023236..0x02323E */
        goto L_0231D8;
    wr16(m, r->a[5] - 0x7F18u, 0x7002u);                             /* 0x023240 */
    wr16(m, r->a[5] - 0x7F1Au, 0x7005u);                             /* 0x023246 */
    wr16(m, r->a[5] - 0x7F1Cu, 0x700Bu);                             /* 0x02324C */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7008u);                             /* 0x023252 */
    wr16(m, r->a[5] - 0x7F20u, 0xD7ADu);                             /* 0x023258 */
    wr32(m, r->a[5] - 0x4524u, 0x244E0u);                            /* 0x02325E */
    wr32(m, r->a[5] - 0x4508u, 0u);                                  /* 0x023266 */
    r->d[7] = rd32(m, r->a[5] - 0x2954u);                            /* 0x02326A */
    r->d[6] = rd32(m, r->a[5] - 0x2964u);                            /* 0x02326E */
    r->d[6] += 0x80000u;                                             /* 0x023272 */
    r->d[5] = 0u;                                                    /* 0x023278 */

L_02327A:
    push_long(m, r, 0x023280u);                                      /* 0x02327A jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int32_t)r->d[6] > (int32_t)rd32(m, r->a[5] - 0x2964u))      /* 0x023280..0x023284 */
        goto L_0232C6;
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x023286 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x02328E */
    r->d[0] -= 0x40u;                                                /* 0x023292 */
    if ((int32_t)r->d[0] >= (int32_t)0x7000u)                        /* 0x023298..0x02329E */
        goto L_0232A6;
    r->d[0] = 0x7000u;                                               /* 0x0232A0 */

L_0232A6:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x0232A6 */
    push_long(m, r, 0x0232B0u);                                      /* 0x0232AA jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    r->d[0] = r->d[7];                                               /* 0x0232B0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7u);                    /* 0x0232B2 */
    r->d[1] = r->d[0];                                               /* 0x0232B4 */
    r->d[7] += r->d[0];                                              /* 0x0232B6 */
    if ((int32_t)r->d[7] <= (int32_t)0x4000u)                        /* 0x0232B8..0x0232BE */
        goto L_0232C6;
    r->d[7] = 0x4000u;                                               /* 0x0232C0 */

L_0232C6:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x0232C6 */
    push_long(m, r, r->d[7]);                                        /* 0x0232CA movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x0232D4u);                                      /* 0x0232CE jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x0232DAu);                                      /* 0x0232D4 jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x0232E0u);                                      /* 0x0232DA jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x0232E0 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x0232E4 */
    push_long(m, r, 0x0232EEu);                                      /* 0x0232E8 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_0232EE:
    r->a[7] += 2u;                                                   /* 0x0232EE */
    if (rd32(m, r->a[5] - 0x4508u) != 0x246C6u)                      /* 0x0232F0..0x0232F8 */
        goto L_023316;
    if ((int8_t)r->d[5] < 0)                                         /* 0x0232FA..0x0232FC */
        goto L_023316;
    push_long(m, r, 0x23A1Au);                                       /* 0x0232FE */
    push_word(m, r, 1u);                                             /* 0x023304 */
    push_long(m, r, 0x02330Eu);                                      /* 0x023308 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x02330E */
    wr32(m, r->a[5] - 0x4124u, 0u);                                  /* 0x023310 */
    r->d[5] = 0xFFFFFFFFu;                                           /* 0x023314 */

L_023316:
    if (rd32(m, r->a[5] - 0x4508u) != 0x246EEu)                      /* 0x023316..0x02331E */
        goto L_02327A;
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x023322 */
    push_long(m, r, 0x238D4u);                                       /* 0x023326 */
    push_word(m, r, 1u);                                             /* 0x02332C */
    push_long(m, r, 0x023336u);                                      /* 0x023330 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x023336 */
    wr16(m, r->a[5] - 0x7F18u, 0x7002u);                             /* 0x023338 */
    wr16(m, r->a[5] - 0x7F1Au, 0x7005u);                             /* 0x02333E */
    wr16(m, r->a[5] - 0x7F1Cu, 0x700Bu);                             /* 0x023344 */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7008u);                             /* 0x02334A */
    wr16(m, r->a[5] - 0x7F20u, 0xD7ADu);                             /* 0x023350 */
    wr32(m, r->a[5] - 0x4724u, 0x24826u);                            /* 0x023356 */
    wr32(m, r->a[5] - 0x4708u, 0u);                                  /* 0x02335E */
    wr32(m, r->a[5] - 0x4124u, 0x2449Eu);                            /* 0x023362 */
    push_long(m, r, 0x023370u);                                      /* 0x02336A jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2954u, 0u);                                  /* 0x023370 */
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x023374 */
    push_long(m, r, 0x02337Eu);                                      /* 0x023378 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x023384u);                                      /* 0x02337E jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x02338Au);                                      /* 0x023384 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x02338A */
    push_long(m, r, 0x023394u);                                      /* 0x02338E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_023394:
    r->a[7] += 2u;                                                   /* 0x023394 */
    push_long(m, r, 0xA2936u);                                       /* 0x023396 */
    push_word(m, r, 0x11u);                                          /* 0x02339C */
    push_long(m, r, 0x0233A6u);                                      /* 0x0233A0 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0233A6 */
    r->d[7] = 0xA00u;                                                /* 0x0233A8 */

L_0233AE:
    push_long(m, r, 0x0233B4u);                                      /* 0x0233AE jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x168000u)    /* 0x0233B4..0x0233BC */
        goto L_0233CE;
    r->d[7] -= 6u;                                                   /* 0x0233BE */
    if ((int32_t)r->d[7] >= (int32_t)0x100u)                         /* 0x0233C0..0x0233C6 */
        goto L_0233CE;
    r->d[7] = 0x100u;                                                /* 0x0233C8 */

L_0233CE:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x0233CE */
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x0233D2 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x0233DA */
    r->d[0] += 0x40u;                                                /* 0x0233DE */
    if ((int32_t)r->d[0] <= (int32_t)0x8300u)                        /* 0x0233E4..0x0233EA */
        goto L_0233F2;
    r->d[0] = 0x8300u;                                               /* 0x0233EC */

L_0233F2:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x0233F2 */
    push_long(m, r, 0x0233FCu);                                      /* 0x0233F6 jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, r->d[7]);                                        /* 0x0233FC movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x023406u);                                      /* 0x023400 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x02340Cu);                                      /* 0x023406 jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x023412u);                                      /* 0x02340C jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x023412 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x023416 */
    push_long(m, r, 0x023420u);                                      /* 0x02341A jsr $14f2.l */
    return Gl_0014F2(m, r);

L_023420:
    r->a[7] += 2u;                                                   /* 0x023420 */
    if (rd32(m, r->a[5] - 0x4708u) != 0x249BEu)                      /* 0x023422..0x02342A */
        goto L_0233AE;
    push_long(m, r, 0x23870u);                                       /* 0x02342C */
    push_word(m, r, 1u);                                             /* 0x023432 */
    push_long(m, r, 0x02343Cu);                                      /* 0x023436 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x02343C */
    push_long(m, r, 0x249D0u);                                       /* 0x02343E */
    push_word(m, r, 1u);                                             /* 0x023444 */
    push_long(m, r, 0x02344Eu);                                      /* 0x023448 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x02344E */
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x023450 */
    wr16(m, r->a[5] - 0x5CE4u, 0u);                                  /* 0x023454 */
    r->d[7] = 0x100u;                                                /* 0x023458 */

L_02345E:
    push_long(m, r, 0x023464u);                                      /* 0x02345E jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE2u) != (uint16_t)1u)        /* 0x023464..0x02346A */
        goto L_02347C;
    r->d[7] += 3u;                                                   /* 0x02346C */
    if ((int32_t)r->d[7] <= (int32_t)0x300u)                         /* 0x02346E..0x023474 */
        goto L_02347C;
    r->d[7] = 0x300u;                                                /* 0x023476 */

L_02347C:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x02347C */
    wr32(m, r->a[5] - 0x3D20u, 0u);                                  /* 0x023480 */
    r->d[0] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x023488 */
    r->d[0] -= 0x40u;                                                /* 0x02348C */
    if ((int32_t)r->d[0] >= (int32_t)0x7000u)                        /* 0x023492..0x023498 */
        goto L_0234A0;
    r->d[0] = 0x7000u;                                               /* 0x02349A */

L_0234A0:
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x0234A0 */
    push_long(m, r, 0x0234AAu);                                      /* 0x0234A4 jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, r->d[7]);                                        /* 0x0234AA movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x0234B4u);                                      /* 0x0234AE jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x0234BAu);                                      /* 0x0234B4 jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x0234C0u);                                      /* 0x0234BA jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x0234C0 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x0234C4 */
    push_long(m, r, 0x0234CEu);                                      /* 0x0234C8 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_0234CE:
    r->a[7] += 2u;                                                   /* 0x0234CE */
    if ((int16_t)rd16(m, r->a[5] - 0x5CE2u) >= 0)                    /* 0x0234D0..0x0234D4 */
        goto L_02345E;
    wr16(m, r->a[5] - 0x5CE2u, 0u);                                  /* 0x0234D6 */
    r->d[7] = rd32(m, r->a[5] - 0x2954u);                            /* 0x0234DA */
    r->d[6] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x0234DE */

L_0234E2:
    push_long(m, r, 0x0234E8u);                                      /* 0x0234E2 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[7] -= 8u;                                                   /* 0x0234E8 */
    if ((int32_t)r->d[7] >= 0)                                       /* 0x0234EA */
        goto L_0234EE;
    r->d[7] = 0u;                                                    /* 0x0234EC */

L_0234EE:
    wr32(m, r->a[5] - 0x2964u, rd32(m, r->a[5] - 0x2964u) + r->d[7]); /* 0x0234EE */
    r->d[6] += 0x20u;                                                /* 0x0234F2 */
    if ((int32_t)r->d[6] <= (int32_t)0x8800u)                        /* 0x0234F8..0x0234FE */
        goto L_023506;
    r->d[6] = 0x8800u;                                               /* 0x023500 */

L_023506:
    r->d[0] = r->d[6];                                               /* 0x023506 */
    r->d[0] &= 0xFFFFFFC0u;                                          /* 0x023508 */
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x02350E */
    push_long(m, r, 0x023518u);                                      /* 0x023512 jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, r->d[7]);                                        /* 0x023518 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x023522u);                                      /* 0x02351C jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x023528u);                                      /* 0x023522 jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x02352Eu);                                      /* 0x023528 jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x02352E movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x023532 */
    push_long(m, r, 0x02353Cu);                                      /* 0x023536 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_02353C:
    r->a[7] += 2u;                                                   /* 0x02353C */
    if (rd32(m, r->a[5] - 0x2954u) != 0u)                            /* 0x02353E..0x023542 */
        goto L_0234E2;
    if (rd32(m, r->a[5] - 0x3D1Cu) != 0x8800u)                       /* 0x023544..0x02354C */
        goto L_0234E2;
    r->d[0] = 0u;                                                    /* 0x02354E */
    wr32(m, r->a[5] - 0x4724u, r->d[0]);                             /* 0x023550 */
    wr32(m, r->a[5] - 0x4524u, r->d[0]);                             /* 0x023554 */
    wr32(m, r->a[5] - 0x4324u, r->d[0]);                             /* 0x023558 */
    wr32(m, r->a[5] - 0x4124u, r->d[0]);                             /* 0x02355C */
    wr8(m, r->a[5] - 0x46F4u, 0u);                                   /* 0x023560 */
    wr8(m, r->a[5] - 0x44F4u, 0u);                                   /* 0x023564 */
    wr8(m, r->a[5] - 0x42F4u, 0u);                                   /* 0x023568 */
    wr8(m, r->a[5] - 0x40F4u, 0u);                                   /* 0x02356C */

L_023570:
    push_long(m, r, 0x023576u);                                      /* 0x023570 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    push_long(m, r, 0x02357Cu);                                      /* 0x023576 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x023582u);                                      /* 0x02357C jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x023586u);                                      /* 0x023582 jsr $2361c(pc) */
    if (sub_02361C(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x023586 */
    push_long(m, r, 0x023590u);                                      /* 0x02358A jsr $14f2.l */
    return Gl_0014F2(m, r);

L_023590:
    r->a[7] += 2u;                                                   /* 0x023590 */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE2u) == 0u)                  /* 0x023592..0x023596 */
        goto L_023570;
    push_long(m, r, 0x238A2u);                                       /* 0x023598 */
    push_word(m, r, 1u);                                             /* 0x02359E */
    push_long(m, r, 0x0235A8u);                                      /* 0x0235A2 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0235A8 */
    push_long(m, r, 0x24FBAu);                                       /* 0x0235AA */
    push_word(m, r, 1u);                                             /* 0x0235B0 */
    push_long(m, r, 0x0235BAu);                                      /* 0x0235B4 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0235BA */
    r->d[6] = rd32(m, r->a[5] - 0x3D1Cu);                            /* 0x0235BC */

L_0235C0:
    push_long(m, r, 0x0235C6u);                                      /* 0x0235C0 jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    r->d[6] -= 0x20u;                                                /* 0x0235C6 */
    if ((int32_t)r->d[6] >= (int32_t)0x7000u)                        /* 0x0235CC..0x0235D2 */
        goto L_0235DA;
    r->d[6] = 0x7000u;                                               /* 0x0235D4 */

L_0235DA:
    r->d[0] = r->d[6];                                               /* 0x0235DA */
    r->d[0] &= 0xFFFFFFC0u;                                          /* 0x0235DC */
    wr32(m, r->a[5] - 0x3D1Cu, r->d[0]);                             /* 0x0235E2 */
    push_long(m, r, 0x0235ECu);                                      /* 0x0235E6 jsr $1327a.l */
    if (Gl_01327A(m, r) < 0)
        return -1;
    push_long(m, r, r->d[7]);                                        /* 0x0235EC movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x0235F6u);                                      /* 0x0235F0 jsr $132b6.l */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x0235FCu);                                      /* 0x0235F6 jsr $28ca8.l */
    if (Gl_028CA8(m, r) < 0)
        return -1;
    push_long(m, r, 0x023600u);                                      /* 0x0235FC jsr $2361c(pc) */
    if (sub_02361C(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                      /* 0x023600 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    push_word(m, r, 1u);                                             /* 0x023604 */
    push_long(m, r, 0x02360Eu);                                      /* 0x023608 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_02360E:
    r->a[7] += 2u;                                                   /* 0x02360E */
    if (rd32(m, r->a[5] - 0x3D1Cu) != 0x7000u)                       /* 0x023610..0x023618 */
        goto L_0235C0;
    goto L_023634;                                                   /* 0x02361A */

    /* Wait for the final task and the player flags. */
L_023634:
    push_word(m, r, 1u);                                             /* 0x023634 */
    push_long(m, r, 0x02363Eu);                                      /* 0x023638 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_02363E:
    r->a[7] += 2u;                                                   /* 0x02363E */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) == 0u)                  /* 0x023640..0x023644 */
        goto L_023634;
    push_long(m, r, 0x02364Cu);                                      /* 0x023646 jsr $5a90.l */
    if (Gl_005A90(m, r) < 0)
        return -1;
    push_long(m, r, 0x25022u);                                       /* 0x02364C */
    push_word(m, r, 1u);                                             /* 0x023652 */
    push_long(m, r, 0x02365Cu);                                      /* 0x023656 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x02365C */

L_02365E:
    push_word(m, r, 0x10u);                                          /* 0x02365E */
    push_long(m, r, 0x023668u);                                      /* 0x023662 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_023668:
    r->a[7] += 2u;                                                   /* 0x023668 */
    if ((int8_t)rd8(m, r->a[5] - 0x5D1Cu) >= 0)                      /* 0x02366A..0x02366E */
        goto L_02365E;

L_023670:
    push_word(m, r, 1u);                                             /* 0x023670 */
    push_long(m, r, 0x02367Au);                                      /* 0x023674 jsr $14f2.l */
    return Gl_0014F2(m, r);

    /* Show GAME OVER for the inactive player. */
L_02367A:
    r->a[7] += 2u;                                                   /* 0x02367A */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EEu)); /* 0x02367C */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)(r->d[7] & 3u);     /* 0x023680 */
    if ((uint8_t)r->d[7] == 0u)                                      /* 0x023684 */
        goto L_023670;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x5D1Au)); /* 0x023686 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] | rd8(m, r->a[5] - 0x5D18u)); /* 0x02368A */
    if ((uint8_t)r->d[0] == 0u)                                      /* 0x02368E */
        goto L_023670;
    if ((uint8_t)rd8(m, r->a[5] - 0x5D1Au) == 0u)                    /* 0x023690..0x023694 */
        goto L_02369C;
    if ((r->d[7] & 1u) == 0u)                                        /* 0x023696..0x02369A */
        goto L_023670;

L_02369C:
    if ((uint8_t)rd8(m, r->a[5] - 0x5D18u) == 0u)                    /* 0x02369C..0x0236A0 */
        goto L_0236A8;
    if ((r->d[7] & 2u) == 0u)                                        /* 0x0236A2..0x0236A6 */
        goto L_023670;

L_0236A8:
    wr8(m, r->a[5] - 0x5CF8u, 0xFFu);                                /* 0x0236A8 */
    if ((uint8_t)rd8(m, r->a[5] - 0x5D1Au) != 0u)                    /* 0x0236AC..0x0236B0 */
        goto L_0236DE;
    r->a[0] = 0x61C04Au;                                             /* 0x0236B2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0xEu));                   /* 0x0236B8 */
    r->d[1] = set_word(r->d[1], (uint16_t)(3u));                     /* 0x0236BC */
    push_long(m, r, 0x0236C4u);                                      /* 0x0236C0 jsr $2922.w */
    if (sub_002922(m, r) < 0)
        return -1;
    r->d[1] = set_word(r->d[1], (uint16_t)(0x4200u));                /* 0x0236C4 */
    r->a[0] = 0x61C048u;                                             /* 0x0236C8 */
    push_long(m, r, 0x0236D4u);                                      /* 0x0236CE jsr $1d58.l + "GAME OVER" */
    if (sub_001D58(m, r) < 0)
        return -1;

L_0236DE:
    if ((uint8_t)rd8(m, r->a[5] - 0x5D18u) != 0u)                    /* 0x0236DE..0x0236E2 */
        goto L_023716;
    r->a[0] = 0x61C74Au;                                             /* 0x0236E4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0xEu));                   /* 0x0236EA */
    r->d[1] = set_word(r->d[1], (uint16_t)(3u));                     /* 0x0236EE */
    push_long(m, r, 0x0236F6u);                                      /* 0x0236F2 jsr $2922.w */
    if (sub_002922(m, r) < 0)
        return -1;
    if ((uint8_t)rd8(m, r->a[5] - 0x5D52u) != 0u)                    /* 0x0236F6..0x0236FA */
        goto L_023716;
    r->d[1] = set_word(r->d[1], (uint16_t)(0x4200u));                /* 0x0236FC */
    r->a[0] = 0x61C9C8u;                                             /* 0x023700 */
    push_long(m, r, 0x02370Cu);                                      /* 0x023706 jsr $1d58.l + "GAME OVER" */
    if (sub_001D58(m, r) < 0)
        return -1;

L_023716:
    push_word(m, r, 1u);                                             /* 0x023716 */
    push_long(m, r, 0x023720u);                                      /* 0x02371A jsr $14f2.l */
    return Gl_0014F2(m, r);

L_023720:
    r->a[7] += 2u;                                                   /* 0x023720 */
    if ((int16_t)rd16(m, r->a[5] - 0x5CE4u) >= 0)                    /* 0x023722..0x023726 */
        goto L_023716;
    push_long(m, r, 0x24EAEu);                                       /* 0x023728 */
    push_word(m, r, 1u);                                             /* 0x02372E */
    push_long(m, r, 0x023738u);                                      /* 0x023732 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x023738 */
    wr8(m, r->a[5] - 0x5D1Cu, 1u);                                   /* 0x02373A */
    wr8(m, r->a[5] - 0x5CF7u, 0xFFu);                                /* 0x023740 */
    wr16(m, r->a[5] - 0x5CFAu, 0xFFFFu);                             /* 0x023744 */
    r->d[7] = rd32(m, r->a[5] - 0x7F3Cu);                            /* 0x02374A */
    r->d[7] = set_word(r->d[7], (uint16_t)(0u));                     /* 0x02374E */
    r->d[6] = 0x10000u;                                              /* 0x023750 */
    r->d[7] += r->d[6];                                              /* 0x023756 */
    wr32(m, r->a[5] - 0x7F3Cu, r->d[7]);                             /* 0x023758 */

L_02375C:
    push_word(m, r, 1u);                                             /* 0x02375C */
    push_long(m, r, 0x023766u);                                      /* 0x023760 jsr $14f2.l */
    return Gl_0014F2(m, r);

    /* Accelerate the exit scroll until both players are off screen. */
L_023766:
    r->a[7] += 2u;                                                   /* 0x023766 */
    r->d[6] += 0xC00u;                                               /* 0x023768 */
    if ((int32_t)r->d[6] <= (int32_t)0x80000u)                       /* 0x02376E..0x023774 */
        goto L_02377C;
    r->d[6] = 0x80000u;                                              /* 0x023776 */

L_02377C:
    r->d[7] += r->d[6];                                              /* 0x02377C */
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);                     /* 0x02377E */
    wr16(m, r->a[5] - 0x7F3Cu, r->d[7]);                             /* 0x023780 */
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);                     /* 0x023784 */
    r->d[1] = r->d[6];                                               /* 0x023786 */
    r->d[0] = 9u;                                                    /* 0x023788 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> (r->d[0] & 63u));       /* 0x02378A */
    r->d[2] = 2u;                                                    /* 0x02378C */
    if ((rd8(m, r->a[5] - 0x34EEu) & 1u) == 0u)                      /* 0x02378E..0x023794 */
        goto L_0237A4;
    wr32(m, r->a[5] - 0x34E0u, rd32(m, r->a[5] - 0x34E0u) - r->d[1]); /* 0x023796 */
    if ((int32_t)rd32(m, r->a[5] - 0x34E0u) > (int32_t)0xFFFF5000u)  /* 0x02379A..0x0237A2 */
        goto L_0237AE;

L_0237A4:
    wr32(m, r->a[5] - 0x34E0u, 0xFFFF5000u);                         /* 0x0237A4 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));           /* 0x0237AC */

L_0237AE:
    if ((rd8(m, r->a[5] - 0x34EEu) & 2u) == 0u)                      /* 0x0237AE..0x0237B4 */
        goto L_0237C4;
    wr32(m, r->a[5] - 0x33E0u, rd32(m, r->a[5] - 0x33E0u) - r->d[1]); /* 0x0237B6 */
    if ((int32_t)rd32(m, r->a[5] - 0x33E0u) > (int32_t)0xFFFF5000u)  /* 0x0237BA..0x0237C2 */
        goto L_0237CE;

L_0237C4:
    wr32(m, r->a[5] - 0x33E0u, 0xFFFF5000u);                         /* 0x0237C4 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));           /* 0x0237CC */

L_0237CE:
    if ((uint16_t)r->d[2] != 0u)                                     /* 0x0237CE..0x0237D0 */
        goto L_02375C;
    if (r->d[6] != 0x80000u)                                         /* 0x0237D2..0x0237D8 */
        goto L_02375C;

L_0237DA:
    push_word(m, r, 1u);                                             /* 0x0237DA */
    push_long(m, r, 0x0237E4u);                                      /* 0x0237DE jsr $14f2.l */
    return Gl_0014F2(m, r);

    /* Decelerate, signal completion and release the task. */
L_0237E4:
    r->a[7] += 2u;                                                   /* 0x0237E4 */
    r->d[6] -= 0xC00u;                                               /* 0x0237E6 */
    if ((int32_t)r->d[6] >= (int32_t)0x28000u)                       /* 0x0237EC..0x0237F2 */
        goto L_0237FA;
    r->d[6] = 0x28000u;                                              /* 0x0237F4 */

L_0237FA:
    r->d[7] += r->d[6];                                              /* 0x0237FA */
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);                     /* 0x0237FC */
    wr16(m, r->a[5] - 0x7F3Cu, r->d[7]);                             /* 0x0237FE */
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);                     /* 0x023802 */
    if (r->d[6] != 0x28000u)                                         /* 0x023804..0x02380A */
        goto L_0237DA;
    wr16(m, r->a[5] - 0x5CFAu, 0xFFFEu);                             /* 0x02380C */
    push_long(m, r, 0x023818u);                                      /* 0x023812 jsr $16d0.l */
    return finish_task(m, r);
}

/* ROM 0x0016D0: mark the current TCB (A6 = [0x413000]) and re-enter the task
 * scheduler loop at 0x001512; it resumes another task's saved register frame. */
static int finish_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x413000u);                         /* 0x0016D0 movea.l $413000.l,a6 */
    wr16(m, r->a[6] - 2u, 0u);                            /* 0x0016D6 clr.w -$2(a6) */

    for (;;) {                                            /* 0x0016DA bra.w $1512 */
        r->a[6] += 0x1FEu;                                /* 0x001512 */
        if (r->a[6] >= 0x413000u) {                       /* 0x001516..0x00151C */
            r->a[7] = rd32(m, 0x413004u);                 /* 0x001520 */
            break;
        }
        uint16_t status = rd16(m, r->a[6]);               /* 0x0014B6 */
        r->a[6] += 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | status;       /* 0x0014B8 */
        if ((status & 0x8000u) == 0u)                     /* 0x0014B8 blt */
            continue;
        r->a[7] = rd32(m, r->a[6]);                       /* 0x0014BC */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(status + 1u);
        if (status == 0xFFFFu) {                          /* 0x0014C0 */
            uint32_t timer = r->a[7] + 0x40u;
            uint16_t remaining = (uint16_t)(rd16(m, timer) - 1u);
            wr16(m, timer, remaining);                    /* 0x0014C2 */
            if (remaining != 0u)                          /* 0x0014C6 */
                continue;
            wr32(m, 0x413000u, r->a[6]);                  /* 0x0014CA */
        } else {
            wr32(m, 0x413000u, r->a[6]);                  /* 0x0014DA */
            wr16(m, r->a[6] + 6u, 0u);                    /* 0x0014E0 */
            wr16(m, r->a[6] - 2u, 0xFFFFu);               /* 0x0014E4 */
        }

        for (unsigned i = 0; i < 8u; ++i) {               /* 0x0014D0, 0x0014E8 */
            r->d[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        for (unsigned i = 0; i < 7u; ++i) {
            r->a[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        break;
    }

    r->sr &= 0xF0FFu;                                     /* 0x0014D4, 0x0014EC, 0x001526 */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                 /* 0x0014D8, 0x0014F0, 0x00152A */
    r->a[7] += 4u;
    return 0;
}

static uint32_t divs_word(uint32_t dividend, int16_t divisor)
{
    int64_t n = (int32_t)dividend;
    int64_t q = n / divisor;
    if (q < -32768 || q > 32767)
        return dividend;
    return ((uint32_t)(n % divisor) << 16) | (uint16_t)q;
}

static int run_layer(const f3mem_t *m, f3regs_t *r, uint32_t fn)
{
    switch (fn) {
    case 0x018CE2u: return sub_018CE2(m, r);
    case 0x018D26u: return sub_018D26(m, r);
    case 0x018DB0u: return sub_018DB0(m, r);
    case 0x018DF4u: return sub_018DF4(m, r);
    case 0x018ECEu: return sub_018ECE(m, r);
    case 0x018F1Cu: return sub_018F1C(m, r);
    case 0x018FDCu: return sub_018FDC(m, r);
    case 0x019106u: return sub_019106(m, r);
    case 0x01912Eu: return sub_01912E(m, r);
    case 0x0191F0u: return sub_0191F0(m, r);
    case 0x019210u: return sub_019210(m, r);
    case 0x01937Eu: return sub_01937E(m, r);
    case 0x0193D2u: return sub_0193D2(m, r);
    case 0x01951Au: return sub_01951A(m, r);
    case 0x019554u: return sub_019554(m, r);
    case 0x019684u: return sub_019684(m, r);
    case 0x0196ACu: return sub_0196AC(m, r);
    case 0x019714u: return sub_019714(m, r);
    case 0x019716u: return sub_019716(m, r);
    case 0x01972Eu: return sub_01972E(m, r);
    case 0x0198AAu: return sub_0198AA(m, r);
    case 0x019934u: return sub_019934(m, r);
    case 0x01995Cu: return sub_01995C(m, r);
    case 0x0199B8u: return sub_0199B8(m, r);
    case 0x019A76u: return sub_019A76(m, r);
    case 0x019A9Eu: return sub_019A9E(m, r);
    case 0x019AFAu: return sub_019AFA(m, r);
    case 0x019BA6u: return sub_019BA6(m, r);
    case 0x019C74u: return sub_019C74(m, r);
    case 0x019D1Au: return sub_019D1A(m, r);
    case 0x019D4Au: return sub_019D4A(m, r);
    case 0x019E0Cu: return sub_019E0C(m, r);
    case 0x01B41Cu: return sub_01B41C(m, r);
    case 0x01B446u: return sub_01B446(m, r);
    case 0x01B48Au: return sub_01B48A(m, r);
    case 0x01B5ECu: return sub_01B5EC(m, r);
    case 0x01B61Eu: return sub_01B61E(m, r);
    case 0x01B646u: return sub_01B646(m, r);
    case 0x01B662u: return sub_01B662(m, r);
    case 0x01BA44u: return sub_01BA44(m, r);
    case 0x01BA6Eu: return sub_01BA6E(m, r);
    case 0x01BA84u: return sub_01BA84(m, r);
    case 0x01BAB2u: return sub_01BAB2(m, r);
    case 0x01BAF8u: return sub_01BAF8(m, r);
    case 0x01BB26u: return sub_01BB26(m, r);
    case 0x01CF12u: return sub_01CF12(m, r);
    case 0x01CF3Eu: return sub_01CF3E(m, r);
    case 0x01CF9Au: return Gl_01CF9A(m, r);
    case 0x01CFFCu: return Gl_01CFFC(m, r);
    case 0x01D030u: return sub_01D030(m, r);
    case 0x01D056u: return sub_01D056(m, r);
    case 0x01D07Cu: return sub_01D07C(m, r);
    case 0x01D0AEu: return sub_01D0AE(m, r);
    case 0x01D10Au: return sub_01D10A(m, r);
    case 0x01D598u: return sub_01D598(m, r);
    case 0x01D5E4u: return sub_01D5E4(m, r);
    case 0x01DA50u: return sub_01DA50(m, r);
    case 0x01DA88u: return sub_01DA88(m, r);
    case 0x01DA9Cu: return sub_01DA9C(m, r);
    case 0x01DB1Au: return sub_01DB1A(m, r);
    case 0x01DBB4u: return sub_01DBB4(m, r);
    case 0x01DBEAu: return sub_01DBEA(m, r);
    case 0x01DC8Eu: return sub_01DC8E(m, r);
    case 0x01DCC6u: return sub_01DCC6(m, r);
    case 0x01DCDAu: return sub_01DCDA(m, r);
    case 0x01DDA6u: return Gl_01DDA6(m, r);
    case 0x01DDDEu: return sub_01DDDE(m, r);
    case 0x01DDF2u: return sub_01DDF2(m, r);
    case 0x0201D2u: return sub_0201D2(m, r);
    case 0x021384u: return sub_021384(m, r);
    case 0x0214F4u: return Gl_0214F4(m, r);
    case 0x02151Au: return Gl_02151A(m, r);
    case 0x021540u: return Gl_021540(m, r);
    case 0x0218C8u: return sub_0218C8(m, r);
    case 0x02190Au: return sub_02190A(m, r);
    case 0x021AE0u: return sub_021AE0(m, r);
    case 0x021B22u: return sub_021B22(m, r);
    case 0x021C5Au: return sub_021C5A(m, r);
    case 0x021C9Cu: return sub_021C9C(m, r);
    case 0x021DE4u: return sub_021DE4(m, r);
    case 0x021E26u: return sub_021E26(m, r);
    case 0x021F24u: return sub_021F24(m, r);
    case 0x021F7Cu: return sub_021F7C(m, r);
    case 0x021FB8u: return sub_021FB8(m, r);
    case 0x022090u: return sub_022090(m, r);
    case 0x0220DCu: return sub_0220DC(m, r);
    case 0x02218Cu: return sub_02218C(m, r);
    case 0x0221DEu: return sub_0221DE(m, r);
    case 0x0222DEu: return sub_0222DE(m, r);
    case 0x02233Eu: return sub_02233E(m, r);
    case 0x022366u: return sub_022366(m, r);
    case 0x0223D0u: return sub_0223D0(m, r);
    case 0x0223FAu: return sub_0223FA(m, r);
    case 0x02242Cu: return sub_02242C(m, r);
    case 0x023E88u: return sub_023E88(m, r);
    case 0x023EA0u: return sub_023EA0(m, r);
    case 0x023EBAu: return sub_023EBA(m, r);
    case 0x023EF4u: return sub_023EF4(m, r);
    case 0x023F2Cu: return sub_023F2C(m, r);
    case 0x02406Au: return sub_02406A(m, r);
    case 0x024082u: return sub_024082(m, r);
    case 0x024292u: return sub_024292(m, r);
    case 0x0242BCu: return sub_0242BC(m, r);
    case 0x024372u: return sub_024372(m, r);
    case 0x0243ACu: return sub_0243AC(m, r);
    case 0x0243DEu: return sub_0243DE(m, r);
    case 0x024404u: return sub_024404(m, r);
    case 0x02443Eu: return sub_02443E(m, r);
    case 0x024478u: return sub_024478(m, r);
    case 0x02449Eu: return sub_02449E(m, r);
    case 0x0244C8u: return sub_0244C8(m, r);
    case 0x0244E0u: return sub_0244E0(m, r);
    case 0x024518u: return sub_024518(m, r);
    case 0x0245C0u: return sub_0245C0(m, r);
    case 0x024826u: return sub_024826(m, r);
    case 0x024860u: return Gl_024860(m, r);
    default: return -1;
    }
}

/* The shared 0x01320E dispatcher only knows the earlier layer handlers.
 * Keep its register save and the five distinct JSR return addresses. */
static int update_layers(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t returns[] = {
        0x01321Cu, 0x013228u, 0x013234u, 0x013240u, 0x01324Cu
    };
    push_long(m, r, r->a[6]);                              /* 0x01320E */
    for (unsigned i = 0; i < 5u; ++i) {                   /* 0x013210..0x013248 */
        r->a[4] = r->a[5] - 0x4724u + i * 0x200u;
        uint32_t fn = rd32(m, r->a[4]);
        if (fn) {
            push_long(m, r, returns[i]);
            if (run_layer(m, r, fn) < 0)
                return -1;
        }
    }
    r->a[6] = rd32(m, r->a[7]);                            /* 0x01324C */
    r->a[7] += 8u;                                         /* 0x01324E */
    return 0;
}
/* ROM 0x001D58: Copy inline text and align the stacked return address. */
static int sub_001D58(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                                      /* 0x001D58 */

L_001D5A:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[1]));  /* 0x001D5A */
    r->a[1] += 1u;
    if ((uint8_t)r->d[1] == 0u)                                      /* 0x001D5C */
        goto L_001D66;
    wr16(m, r->a[0], r->d[1]);                                       /* 0x001D5E */
    r->a[0] = r->a[0] + 0x80u;                                       /* 0x001D60 */
    goto L_001D5A;                                                   /* 0x001D64 */

L_001D66:
    r->d[0] = r->a[1];                                               /* 0x001D66 */
    r->d[0] += 1u;                                                   /* 0x001D68 */
    r->d[0] = r->d[0] & ~1u;                                         /* 0x001D6A */
    wr32(m, r->a[7], r->d[0]);                                       /* 0x001D6E */
    r->a[7] += 4u;                                                   /* 0x001D70 */
    return 0;
}

/* ROM 0x002922: Clear a text rectangle by columns. */
static int sub_002922(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, r->d[7]);                                        /* 0x002922 */
    r->d[7] = set_word(r->d[7], (uint16_t)(0u));                     /* 0x002924 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x002926 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x002928 */
    r->a[0] += 2u;                                                   /* 0x00292A */

L_00292C:
    push_long(m, r, r->a[0]);                                        /* 0x00292C */
    push_word(m, r, r->d[1]);                                        /* 0x00292E */

L_002930:
    r->a[0] -= 2u;                                                   /* 0x002930 */
    wr16(m, r->a[0], r->d[7]);
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x002932 */
    if ((uint16_t)r->d[1] != 0xFFFFu)
        goto L_002930;
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, r->a[7])));       /* 0x002936 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                                      /* 0x002938 */
    r->a[7] += 4u;
    r->a[0] = r->a[0] + 0x80u;                                       /* 0x00293A */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x00293E */
    if ((uint16_t)r->d[0] != 0xFFFFu)
        goto L_00292C;
    r->d[7] = set_word(r->d[7], (uint16_t)(rd16(m, r->a[7])));       /* 0x002942 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                                   /* 0x002944 */
    return 0;
}

/* ROM 0x00DD66: Generate the projection table for the scrolling layer. */
static int sub_00DD66(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[1] + 2u, r->d[5]);                                  /* 0x00DD66 */
    if ((int32_t)r->d[4] < 0)                                        /* 0x00DD6A..0x00DD6C */
        goto L_00DD72;
    wr16(m, r->a[1], 0u);                                            /* 0x00DD6E */
    goto L_00DD76;                                                   /* 0x00DD70 */

L_00DD72:
    wr16(m, r->a[1], 1u);                                            /* 0x00DD72 */

L_00DD76:
    r->a[3] = r->d[0];                                               /* 0x00DD76 */
    r->a[4] = r->d[1];                                               /* 0x00DD78 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[4]));                /* 0x00DD7A */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x00DD7C */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x00DD7E */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                     /* 0x00DD80 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] & 0x7FFFu));      /* 0x00DD82 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x00DD86 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x00DD88 */
    r->a[2] = r->a[1] + 8u;                                          /* 0x00DD8A */
    r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, r->a[5] - 0x293Cu))); /* 0x00DD8E */
    if ((uint16_t)rd16(m, r->a[1]) != 0u)                            /* 0x00DD92..0x00DD94 */
        goto L_00DE0A;

L_00DD96:
    r->d[0] = r->d[2];                                               /* 0x00DD96 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00DD98 */
    push_long(m, r, 0x00DDA0u);                                      /* 0x00DD9A jsr $a3f6.l */
    if (Gl_00A3F6(m, r) < 0)
        return -1;
    r->d[0] = (uint32_t)((int16_t)r->d[0] * (int16_t)r->d[1]);       /* 0x00DDA0 */
    r->d[0] += r->a[4];                                              /* 0x00DDA2 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00DDA4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[5]));      /* 0x00DDA6 */
    if ((int16_t)r->d[0] >= 0)                                       /* 0x00DDA8 */
        goto L_00DDCE;
    r->d[2] += r->d[3];                                              /* 0x00DDAA */
    wr16(m, r->a[1] + 2u, rd16(m, r->a[1] + 2u) + 1u);               /* 0x00DDAC */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x00DDB0 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_00DD96;
    wr16(m, r->a[1], 0xFFFFu);                                       /* 0x00DDB4 */
    r->a[7] += 4u;                                                   /* 0x00DDB8 */
    return 0;

L_00DDBA:
    r->d[0] = r->d[2];                                               /* 0x00DDBA */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00DDBC */
    push_long(m, r, 0x00DDC4u);                                      /* 0x00DDBE jsr $a3f6.l */
    if (Gl_00A3F6(m, r) < 0)
        return -1;
    r->d[0] = (uint32_t)((int16_t)r->d[0] * (int16_t)r->d[1]);       /* 0x00DDC4 */
    r->d[0] += r->a[4];                                              /* 0x00DDC6 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00DDC8 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[5]));      /* 0x00DDCA */
    if ((int16_t)r->d[0] < 0)                                        /* 0x00DDCC */
        goto L_00DDFA;

L_00DDCE:
    wr16(m, r->a[2] + 4u, r->d[0]);                                  /* 0x00DDCE */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[6] & 63u) >= 16u ? 0 : (uint16_t)r->d[0] >> (r->d[6] & 63u))); /* 0x00DDD2 */
    if ((uint16_t)r->d[0] == 0u)                                     /* 0x00DDD4 */
        goto L_00DDFA;
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - r->d[0]));           /* 0x00DDD6 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x100u));       /* 0x00DDD8 */
    wr16(m, r->a[2] + 6u, r->d[0]);                                  /* 0x00DDDC */
    r->d[0] = r->d[2];                                               /* 0x00DDE0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00DDE2 */
    push_long(m, r, 0x00DDEAu);                                      /* 0x00DDE4 jsr $a454.l */
    if (Gl_00A454(m, r) < 0)
        return -1;
    r->d[0] = (uint32_t)((int16_t)r->d[0] * (int16_t)r->d[4]);       /* 0x00DDEA */
    r->d[0] += r->a[3];                                              /* 0x00DDEC */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8u);                    /* 0x00DDEE */
    wr32(m, r->a[2], r->d[0]);                                       /* 0x00DDF0 */
    r->a[2] += 8u;                                                   /* 0x00DDF2 */
    r->d[2] += r->d[3];                                              /* 0x00DDF4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x00DDF6 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_00DDBA;

L_00DDFA:
    r->d[0] = r->a[2];                                               /* 0x00DDFA */
    r->d[0] -= r->a[1];                                              /* 0x00DDFC */
    r->d[0] -= 8u;                                                   /* 0x00DDFE */
    return Gl_00DE00(m, r);

L_00DE0A:
    r->d[0] = r->d[2];                                               /* 0x00DE0A */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00DE0C */
    push_long(m, r, 0x00DE14u);                                      /* 0x00DE0E jsr $a3f6.l */
    if (Gl_00A3F6(m, r) < 0)
        return -1;
    r->d[0] = (uint32_t)((int16_t)r->d[0] * (int16_t)r->d[1]);       /* 0x00DE14 */
    r->d[0] += r->a[4];                                              /* 0x00DE16 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00DE18 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[5]));      /* 0x00DE1A */
    if ((int16_t)r->d[0] >= 0)                                       /* 0x00DE1C */
        goto L_00DDCE;
    r->d[2] += r->d[3];                                              /* 0x00DE1E */
    wr16(m, r->a[1] + 2u, rd16(m, r->a[1] + 2u) - 1u);               /* 0x00DE20 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x00DE24 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_00DE0A;
    wr16(m, r->a[1], 0xFFFFu);                                       /* 0x00DE28 */
    r->a[7] += 4u;                                                   /* 0x00DE2C */
    return 0;
}

/* ROM 0x005948: Start the three-frame flash. */
static int sub_005948(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] - 0x5CF2u, 3u);                     /* 0x005948 */
    r->a[7] += 4u;                                       /* 0x00594E */
    return 0;
}

/* ROM 0x005A5A: Read the sound's default volume. */
static int sub_005A5A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);                            /* 0x005A5A */
    r->a[0] = rd32(m, r->a[5] + 0x709Cu);                /* 0x005A5C */
    uint32_t record = rd32(m, r->a[0] + (uint32_t)(int16_t)r->d[0] * 4u);
    r->d[0] = set_word(r->d[0], rd8(m, record + 2u));     /* 0x005A60..0x005A66 */
    r->a[0] = rd32(m, r->a[7]);                          /* 0x005A6A */
    r->a[7] += 8u;                                       /* 0x005A6C */
    return 0;
}

/* ROM 0x005A6E: Queue the selected track through the full packet dispatcher. */
static int sub_005A6E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t track = (uint16_t)r->d[0];
    if (track && track <= 14u) {                         /* 0x005A6E..0x005A76 */
        wr16(m, r->a[5] - 0x5CEAu, track);                /* 0x005A78 */
        wr16(m, r->a[5] - 0x5CE8u, track);                /* 0x005A7C */
        r->a[0] = 0x5A3Cu + track * 2u;                  /* 0x005A80 */
        push_word(m, r, rd16(m, r->a[0]));               /* 0x005A84 */
        push_long(m, r, 0x005A8Cu);                      /* 0x005A86 */
        if (sub_0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                   /* 0x005A8C */
    }
    r->a[7] += 4u;                                       /* 0x005A8E */
    return 0;
}

/* ROM 0x0B594C: Send a volume ramp if the channel is active. */
static int sub_0B594C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[2]);                            /* 0x0B594C movem.l d0-d1/a0-a2 */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    uint32_t args = r->a[7] + 24u;
    int16_t id = rd16(m, args);                          /* 0x0B5950 */
    uint32_t table = rd32(m, r->a[5] + 0x709Cu);         /* 0x0B5954 */
    uint32_t sound = rd32(m, table + (uint32_t)id * 4u) + 1u; /* 0x0B5958..0x0B595C */
    uint8_t channel = rd8(m, sound);                     /* 0x0B5960..0x0B5962 */
    if (rd8(m, r->a[5] + 0x70A2u + (channel & 127u))) {  /* 0x0B5964..0x0B5970 */
        r->a[1] = 0xC00000u;                             /* 0x0B5972 */
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1); /* 0x0B5978..0x0B597C */
        for (unsigned i = 5; i <= 7; i += 2) {           /* 0x0B597E..0x0B5990 */
            if (rd8(m, args + i) & 0x80u)
                wr8(m, args + i, rd8(m, sound + 1u));
        }
        uint32_t msg = r->a[5] + 0x7122u;                /* 0x0B5996 */
        wr16(m, msg, 0x0789u);                           /* 0x0B599A */
        wr8(m, msg + 2u, channel);                       /* 0x0B599E */
        wr8(m, msg + 3u, rd8(m, args + 5u));              /* 0x0B59A0 */
        wr8(m, msg + 4u, rd8(m, args + 7u));              /* 0x0B59A4 */
        wr8(m, msg + 5u, rd8(m, args + 3u));              /* 0x0B59A8 */
        wr8(m, msg + 6u, 0u);                            /* 0x0B59AC */
        push_long(m, r, 0x0B59B4u);                      /* 0x0B59B0 */
        sub_0B55EA(m, r);
        wr16(m, 0xC00480u, r->d[1] * 2u);                /* 0x0B59B4..0x0B59B6 */
    }
    r->d[0] = rd32(m, r->a[7]);                          /* 0x0B59BA */
    r->d[1] = rd32(m, r->a[7] + 4u);
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = rd32(m, r->a[7] + 8u + i * 4u);
    r->a[7] += 24u;                                      /* 0x0B59BE */
    return 0;
}

/* ROM 0x009E4E: Signed wave sample for the low byte of D0. */
static int sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x9EF6u;                                  /* 0x009E4E */
    uint32_t index = (uint8_t)r->d[0];                   /* 0x009E52 */
    r->d[0] = (uint32_t)(int16_t)rd16(m, r->a[0] + index * 2u); /* 0x009E56..0x009E5A */
    r->a[7] += 4u;                                       /* 0x009E5C */
    return 0;
}

/* ROM 0x00F60C: Flipped projection, entered after reading the strip header. */
static int flipped_strip(const f3mem_t *m, f3regs_t *r)
{
    r->d[5] = set_word(r->d[5], 224u);                    /* 0x00F61A */
    r->a[1] = rd32(m, r->a[5] - 0x2948u);                /* 0x00F61E */
    r->a[2] = rd32(m, r->a[5] - 0x5CC0u);                /* 0x00F622 */
    r->a[3] = 0xFD6Cu;                                   /* 0x00F626 */
    int have_edge = 0, clipped = 0;
    do {
        /* 0x00F62A..0x00F636, 0x00F644..0x00F650, 0x00F69C..0x00F6A8 */
        uint32_t x = rd32(m, r->a[4]) - r->a[1];
        int16_t scale = rd16(m, r->a[4] + 4u);
        r->a[4] += 6u;
        if (!scale)
            return -1;
        int64_t q = (int64_t)(int32_t)x / scale;
        r->d[1] = divs_word(x, scale);
        if (q < -32768 || q > 32767) {
            if (have_edge)
                break;
            clipped = 0;                                 /* 0x00F656..0x00F65E */
        } else {
            r->d[1] = set_word(r->d[1], r->d[1] + 112u);
            if ((uint16_t)r->d[1] >= 224u) {
                if (!have_edge) {                        /* 0x00F662..0x00F67E */
                    r->d[1] = set_word(r->d[1], r->d[1] - 112u);
                    r->d[3] = (int16_t)r->d[1] < 0 ? 0u : set_word(r->d[3], 223u);
                    clipped = 1;
                } else {                                 /* 0x00F682..0x00F698 */
                    r->d[1] = (int16_t)r->d[1] > 112 ? set_word(r->d[1], 224u) : 0xFFFFFFFFu;
                    if ((uint16_t)r->d[1] == (uint16_t)r->d[3])
                        break;
                }
            } else if (!have_edge) {
                if (clipped) {                           /* 0x00F652..0x00F654 */
                    r->d[6] = set_word(r->d[6], r->d[6] - 1u);
                } else {                                 /* 0x00F638..0x00F640 */
                    r->d[3] = set_word(r->d[3], r->d[1]);
                    have_edge = 1;
                    r->a[4] += 2u;
                    goto next;
                }
                have_edge = 1;
            }
        }
        if (have_edge && (uint16_t)r->d[1] != (uint16_t)r->d[3]) { /* 0x00F6AA..0x00F6AE */
            int step = (int16_t)r->d[1] < (int16_t)r->d[3] ? -1 : 1;
            r->d[2] = set_word(r->d[2], rd16(m, r->a[4]));
            r->d[0] = set_word(r->d[0], r->d[3] - r->d[6]);
            do {                                         /* 0x00F6B0..0x00F6D2, 0x00F6DE..0x00F700 */
                uint32_t line = r->a[2] + (uint32_t)(int16_t)r->d[3] * 2u;
                wr8(m, line + 0x4000u, r->d[2]);
                r->d[0] = set_word(r->d[0], r->d[0] & 511u);
                wr16(m, line, r->d[0]);
                r->d[0] = set_word(r->d[0], r->d[0] + step);
                wr16(m, line + 0x6000u, rd16(m, r->a[3] + (uint32_t)(int16_t)r->d[2] * 2u));
                r->d[3] = set_word(r->d[3], r->d[3] + step);
            } while ((uint16_t)r->d[3] != (uint16_t)r->d[1]);
        }
        r->a[4] += 2u;
        r->d[6] = set_word(r->d[6], r->d[6] + 1u);        /* 0x00F6D4, 0x00F702, 0x00F70C */
next:
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);        /* 0x00F6D6, 0x00F704, 0x00F710 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->a[0] = rd32(m, r->a[5] - 0x5CA0u);                /* 0x00F718 */
    wr16(m, r->a[0] - 2u, 0u);                           /* 0x00F71C */
    wr16(m, r->a[0] + 0x1C0u, 0u);                       /* 0x00F720 */
    r->a[7] += 4u;                                       /* 0x00F724 */
    return 0;
}

/* ROM 0x00F4E0: Project the forward strip produced with D4 = 0 at 019452. */
static int sub_00F4E0(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[4]) < 0) {                /* 0x00F4E0..0x00F4E8 */
        r->a[7] += 4u;
        return 0;
    }
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 2u)); /* 0x00F4F2, 0x00F60C */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 4u)); /* 0x00F4F6, 0x00F610 */
    r->a[4] += 8u;                                      /* 0x00F4FA, 0x00F614 */
    r->d[4] = set_word(r->d[4], 0x70u);                  /* 0x00F4FC, 0x00F616 */
    if (!rd8(m, r->a[5] - 0x5D51u))                     /* 0x00F4EA..0x00F4EE */
        return Gl_00F500(m, r);
    return flipped_strip(m, r);
}

/* The two nested tasks return 1 at RTS and 0 when the scheduler takes over.
 * On resumption the word argument still precedes the caller's return PC. */
/* ROM 0x013414: Clear one 1 KiB strip per scheduler segment. */
static int clear_strip(const f3mem_t *m, f3regs_t *r, int resume)
{
    if (resume) {
        r->a[7] += 2u;                                   /* 0x01342C */
        r->d[2] = set_word(r->d[2], r->d[2] - 1u);       /* 0x01342E */
        if ((uint16_t)r->d[2] == 0xFFFFu) {
            r->pc = rd32(m, r->a[7]);                    /* 0x013432 */
            r->a[7] += 4u;
            return 1;
        }
    } else {
        r->d[0] = 0u;                                    /* 0x013414 */
        r->d[2] = 7u;                                    /* 0x013416 */
    }
    r->d[1] = set_word(r->d[1], 0xFFu);                  /* 0x013418 */
    do {
        wr32(m, r->a[0], r->d[0]);                       /* 0x01341C */
        r->a[0] += 4u;
        r->d[1] = set_word(r->d[1], r->d[1] - 1u);       /* 0x01341E */
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    push_word(m, r, 1u);                                 /* 0x013422 */
    push_long(m, r, 0x01342Cu);                          /* 0x013426 */
    return Gl_0014F2(m, r);
}

/* ROM 0x013090: All five initial tile streams here use writer 0.
 * Bit 15 requests a yield before decoding this strip's remaining fields. */
static int load_strips(const f3mem_t *m, f3regs_t *r, int resume)
{
    if (resume) {
        r->a[7] += 2u;                                   /* 0x0130A6 */
        goto draw;
    }
    for (;;) {
        r->d[0] = set_word(r->d[0], rd16(m, r->a[2]));   /* 0x013090 */
        r->a[2] += 2u;
        if ((int16_t)r->d[0] < 0) {                      /* 0x013092 */
            if ((uint16_t)r->d[0] == 0xFFFFu) {          /* 0x013094..0x013098 */
                r->pc = rd32(m, r->a[7]);                /* 0x01309A */
                r->a[7] += 4u;
                return 1;
            }
            push_word(m, r, 1u);                         /* 0x01309C */
            push_long(m, r, 0x0130A6u);                  /* 0x0130A0 */
            return Gl_0014F2(m, r);
        }
draw:
        r->d[0] = set_word(r->d[0], r->d[0] & 0x1FFu);   /* 0x0130A8..0x0130AE */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);     /* 0x0130B2 */
        r->d[2] = set_word(r->d[2], rd16(m, r->a[2]));   /* 0x0130B4 */
        r->a[2] += 2u;
        r->a[0] = r->a[3] + (uint32_t)(int16_t)r->d[2];   /* 0x0130B6 */
        r->d[1] = rd32(m, r->a[2]);                      /* 0x0130BA */
        r->a[2] += 4u;
        r->d[2] = r->d[1] & 0x0FFFFFFFu;                 /* 0x0130BC..0x0130BE */
        r->a[1] = r->d[2];                               /* 0x0130C4 */
        r->d[1] = ((r->d[1] << 3) | (r->d[1] >> 29)) & 0xFFFF0007u; /* 0x0130C6..0x0130C8 */
        push_long(m, r, 0x0130D2u);                      /* 0x0130CC */
        if (Gl_001F7C(m, r) < 0)
            return -1;
    }                                                    /* 0x0130D2 */
}

/* ROM 0x0024A4: Clear a rectangle with 0x100 bytes between rows. */
static void clear_tiles(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, r->d[2]);                            /* 0x0024A4 */
    r->d[2] = 0u;                                        /* 0x0024A6 */
    for (unsigned y = 0; y <= (uint16_t)r->d[1]; ++y) {  /* 0x0024A8..0x0024BA */
        r->a[1] = r->a[0];
        for (unsigned x = 0; x <= (uint16_t)r->d[0]; ++x) {
            wr32(m, r->a[1], 0u);
            r->a[1] += 4u;
        }
        r->a[0] += 0x100u;
    }
    r->d[1] = 0xFFFFFFFFu;
    r->d[2] = rd16(m, r->a[7]);                          /* 0x0024BE */
    r->a[7] += 6u;                                       /* 0x0024C0 */
}

/* ROM 0x01311A: Follow strip links and dispatch flipped tile writers too. */
static int sub_01311A(const f3mem_t *m, f3regs_t *r)
{
    static int (*const writers[])(const f3mem_t *, f3regs_t *) = {
        Gl_001F7C, Gl_0021A8, Gl_00208C, Gl_002320,        /* 0x0130D4..0x0130E0 */
        Gl_002000, Gl_002260, Gl_002116, Gl_0023DE         /* 0x0130E4..0x0130F0 */
    };
    uint32_t layer = r->a[4];
    int16_t plane = rd16(m, layer + 4u);                  /* 0x01311A */
    r->a[3] = rd32(m, 0x131D8u + (uint32_t)plane * 4u) + 0x1000u; /* 0x01311E..0x013124 */
    uint16_t column = rd16(m, layer + 0x1Au) + 64u;       /* 0x013128..0x01312C */
    wr16(m, layer + 0x1Au, column);                       /* 0x013130 */
    r->a[3] += ((column + 0x140u) & 0x3F0u) >> 2;         /* 0x013134..0x01313E */
    r->a[2] = rd32(m, layer + 0x1Cu);                     /* 0x013140 */
    do {
        uint16_t cmd = rd16(m, r->a[2]);                  /* 0x013144 */
        r->a[2] += 2u;
        if (cmd & 0x8000u) {                              /* 0x013146 */
            r->d[0] = set_word(r->d[0], cmd & 255u);      /* 0x013186 */
            if ((uint8_t)cmd == 1u) {                     /* 0x01318A..0x013190 */
                r->a[2] = rd32(m, r->a[2]);               /* 0x01319A */
                continue;                                 /* 0x01319C..0x0131A0 */
            }
            if ((uint8_t)cmd != 0u) {
                r->a[2] -= 2u;                            /* 0x013192 */
                break;
            }
        }
        uint32_t pos = r->a[2];                           /* 0x01314E..0x013160, 0x0131A8..0x0131BA */
        r->a[0] = r->a[3] + (uint32_t)(int8_t)rd8(m, pos) * 256u
                         + (uint32_t)(int8_t)rd8(m, pos + 1u) * 4u;
        if (cmd & 0x8000u) {
            r->d[1] = rd8(m, pos + 2u);                   /* 0x0131BC..0x0131BE */
            r->d[0] = rd8(m, pos + 3u);                   /* 0x0131C0..0x0131C2 */
            r->a[2] += 4u;
            push_long(m, r, 0x0131CAu);                   /* 0x0131C4 */
            clear_tiles(m, r);
        } else {
            r->d[0] = ((cmd & 511u) << 16) | (r->d[0] >> 16); /* 0x013148..0x01314C */
            uint32_t src = rd32(m, pos + 2u);             /* 0x013162 */
            r->a[2] += 6u;
            r->d[2] = src & 0x0FFFFFFFu;                  /* 0x013164..0x013166 */
            r->a[1] = r->d[2];                            /* 0x01316C */
            r->d[1] = ((src << 3) | (src >> 29)) & 0xFFFF0007u; /* 0x01316E..0x013170 */
            push_long(m, r, 0x01317Au);                   /* 0x013174 */
            if (writers[src >> 29](m, r) < 0)
                return -1;
        }
    } while (!(rd8(m, r->a[2]) & 0x40u));                 /* 0x01317A..0x01317E, 0x0131CA..0x0131CE */
    wr32(m, layer + 0x1Cu, r->a[2]);                       /* 0x013180, 0x013194, 0x0131A2, 0x0131D2 */
    r->a[7] += 4u;                                        /* 0x013184, 0x013198, 0x0131A6, 0x0131D6 */
    return 0;
}

/* ROM 0x01310A: Advance the tile stream when the next column is due. */
static int sub_01310A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[4] + 0x18u))); /* 0x01310A */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[4] + 0x1Au))); /* 0x01310E */
    if ((int16_t)r->d[0] >= (int16_t)0x40u)                          /* 0x013112..0x013116 */
        return sub_01311A(m, r);
    return Gl_013118(m, r);
}

/* ROM 0x018B34: Play the timed music transition. */
static int sub_018B34(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x018B3Eu: goto L_018B3E;
    case 0x018B50u: goto L_018B50;
    case 0x018B62u: goto L_018B62;
    default: break;
    }

    push_word(m, r, 0xF0u);                                          /* 0x018B34 */
    push_long(m, r, 0x018B3Eu);                                      /* 0x018B38 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_018B3E:
    r->a[7] += 2u;                                                   /* 0x018B3E */
    push_long(m, r, 0x018B46u);                                      /* 0x018B40 jsr $5ab2.l */
    if (Gl_005AB2(m, r) < 0)
        return -1;
    push_word(m, r, 0x70u);                                          /* 0x018B46 */
    push_long(m, r, 0x018B50u);                                      /* 0x018B4A jsr $14f2.l */
    return Gl_0014F2(m, r);

L_018B50:
    r->a[7] += 2u;                                                   /* 0x018B50 */
    push_long(m, r, 0x018B58u);                                      /* 0x018B52 jsr $5a90.l */
    if (Gl_005A90(m, r) < 0)
        return -1;
    push_word(m, r, 8u);                                             /* 0x018B58 */
    push_long(m, r, 0x018B62u);                                      /* 0x018B5C jsr $14f2.l */
    return Gl_0014F2(m, r);

L_018B62:
    r->a[7] += 2u;                                                   /* 0x018B62 */
    r->d[0] = 0xAu;                                                  /* 0x018B64 */
    push_long(m, r, 0x018B6Cu);                                      /* 0x018B66 jsr $5a6e.l */
    if (sub_005A6E(m, r) < 0)
        return -1;
    push_long(m, r, 0x018B72u);                                      /* 0x018B6C jsr $16d0.l */
    return finish_task(m, r);
}

/* ROM 0x018B72: Start sound 36 and change its volume in two steps. */
static int sub_018B72(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x018BA8u: goto L_018BA8;
    case 0x018BB4u: goto L_018BB4;
    case 0x018BD6u: goto L_018BD6;
    default: break;
    }

    push_word(m, r, 0x36u);                                          /* 0x018B72 */
    push_long(m, r, 0x018B7Cu);                                      /* 0x018B76 jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                   /* 0x018B7C */
    r->d[0] = set_word(r->d[0], 0x44u);                              /* 0x018B7E */
    push_long(m, r, 0x018B88u);                                      /* 0x018B82 jsr $5a5a.l */
    if (sub_005A5A(m, r) < 0)
        return -1;
    push_word(m, r, r->d[0]);                                        /* 0x018B88 */
    push_word(m, r, 0u);                                             /* 0x018B8A */
    push_word(m, r, 0x42u);                                          /* 0x018B8E */
    push_word(m, r, 0x36u);                                          /* 0x018B92 */
    push_long(m, r, 0x018B9Cu);                                      /* 0x018B96 jsr $b594c.l */
    if (sub_0B594C(m, r) < 0)
        return -1;
    r->a[7] += 8u;                                                   /* 0x018B9C */
    push_word(m, r, 0x168u);                                         /* 0x018B9E */
    push_long(m, r, 0x018BA8u);                                      /* 0x018BA2 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_018BA8:
    r->a[7] += 2u;                                                   /* 0x018BA8 */
    push_word(m, r, 0x1A4u);                                         /* 0x018BAA */
    push_long(m, r, 0x018BB4u);                                      /* 0x018BAE jsr $14f2.l */
    return Gl_0014F2(m, r);

L_018BB4:
    r->a[7] += 2u;                                                   /* 0x018BB4 */
    push_word(m, r, 0u);                                             /* 0x018BB6 */
    push_word(m, r, r->d[0]);                                        /* 0x018BBA */
    push_word(m, r, 0x4Du);                                          /* 0x018BBC */
    push_word(m, r, 0x36u);                                          /* 0x018BC0 */
    push_long(m, r, 0x018BCAu);                                      /* 0x018BC4 jsr $b594c.l */
    if (sub_0B594C(m, r) < 0)
        return -1;
    r->a[7] += 8u;                                                   /* 0x018BCA */
    push_word(m, r, 0x30Cu);                                         /* 0x018BCC */
    push_long(m, r, 0x018BD6u);                                      /* 0x018BD0 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_018BD6:
    r->a[7] += 2u;                                                   /* 0x018BD6 */
    push_word(m, r, 0x36u);                                          /* 0x018BD8 */
    push_long(m, r, 0x018BE2u);                                      /* 0x018BDC jsr $b57d2.l */
    if (Gl_0B57D2(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                   /* 0x018BE2 */
    push_long(m, r, 0x018BEAu);                                      /* 0x018BE4 jsr $16d0.l */
    return finish_task(m, r);
}

/* ROM 0x018CE2: Set up the first speed-limited layer. */
static int sub_018CE2(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x18D72u);                                       /* 0x018CE2 */
    push_word(m, r, 1u);                                             /* 0x018CE8 */
    push_long(m, r, 0x018CF2u);                                      /* 0x018CEC jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x018CF2 */
    r->d[1] = 0x1Eu;                                                 /* 0x018CF4 */
    r->d[0] = set_word(r->d[0], 0x2804u);                            /* 0x018CF6 */
    r->a[0] = 0x18046u;                                              /* 0x018CFA */
    push_long(m, r, 0x018D02u);                                      /* 0x018CFE jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_long(m, r, 0x018D08u);                                      /* 0x018D02 jsr $13024.l */
    if (Gl_013024(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x106u);                                /* 0x018D08 */
    r->d[0] = 0x50000u;                                              /* 0x018D0E */
    r->d[1] = set_word(r->d[1], 0xD556u);                            /* 0x018D14 */
    r->a[0] = 0x18D5Cu;                                              /* 0x018D18 */
    push_long(m, r, 0x018D20u);                                      /* 0x018D1C jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x18D26u);                                      /* 0x018D20 */
    return sub_018D26(m, r);
}

/* ROM 0x018D26: Limit the scroll speed for this layer only. */
static int sub_018D26(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, rd32(m, r->a[5] - 0x2954u));                     /* 0x018D26 */
    /* 0x018D2A cmpi.l #$c0, -$2954(a5) */
    if ((int32_t)rd32(m, r->a[5] - 0x2954u) <= 0xC0)                 /* 0x018D32 */
        goto L_018D4A;
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x018D34 */
    r->d[0] -= 0xC0u;                                                /* 0x018D38 */
    r->d[0] = (int32_t)r->d[0] >> 3u;                                /* 0x018D3E */
    r->d[0] += 0xC0u;                                                /* 0x018D40 */
    wr32(m, r->a[5] - 0x2954u, r->d[0]);                             /* 0x018D46 */

L_018D4A:
    push_long(m, r, 0x018D50u);                                      /* 0x018D4A jsr $12b24.l */
    if (Gl_012B24(m, r) < 0)
        return -1;
    push_long(m, r, 0x018D56u);                                      /* 0x018D50 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2954u, rd32(m, r->a[7]));                    /* 0x018D56 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                   /* 0x018D5A */
    return 0;
}

/* DATA 0x018D5C-0x018D71: looping scroll commands used by 018D18. */

/* ROM 0x018D72: Load the initial tile strips into layer 1. */
static int sub_018D72(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x018D80u: goto L_018D80;
    default: break;
    }

    r->a[3] = 0x612000u;                                             /* 0x018D72 */
    r->a[2] = 0x18D86u;                                              /* 0x018D78 */
    push_long(m, r, 0x018D80u);                                      /* 0x018D7C jsr $13090(pc) */
    rc = load_strips(m, r, 0);
    if (rc <= 0)
        return rc;

L_018D80:
    push_long(m, r, 0x018D86u);                                      /* 0x018D80 jsr $16d0.l */
    return finish_task(m, r);
}

/* DATA 0x018D86-0x018DAF: tilemap commands loaded at 018D78. */

/* ROM 0x018DB0: Set up the second speed-limited layer. */
static int sub_018DB0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x18E90u);                                       /* 0x018DB0 */
    push_word(m, r, 1u);                                             /* 0x018DB6 */
    push_long(m, r, 0x018DC0u);                                      /* 0x018DBA jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x018DC0 */
    r->d[1] = 0x1Eu;                                                 /* 0x018DC2 */
    r->d[0] = set_word(r->d[0], 0x2804u);                            /* 0x018DC4 */
    r->a[0] = 0x18046u;                                              /* 0x018DC8 */
    push_long(m, r, 0x018DD0u);                                      /* 0x018DCC jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_long(m, r, 0x018DD6u);                                      /* 0x018DD0 jsr $13024.l */
    if (Gl_013024(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x106u);                                /* 0x018DD6 */
    r->d[0] = 0x50000u;                                              /* 0x018DDC */
    r->d[1] = set_word(r->d[1], 0xD556u);                            /* 0x018DE2 */
    r->a[0] = 0x18E2Au;                                              /* 0x018DE6 */
    push_long(m, r, 0x018DEEu);                                      /* 0x018DEA jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x18DF4u);                                      /* 0x018DEE */
    return sub_018DF4(m, r);
}

/* ROM 0x018DF4: Limit the scroll speed for this layer only. */
static int sub_018DF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, rd32(m, r->a[5] - 0x2954u));                     /* 0x018DF4 */
    /* 0x018DF8 cmpi.l #$c0, -$2954(a5) */
    if ((int32_t)rd32(m, r->a[5] - 0x2954u) <= 0xC0)                 /* 0x018E00 */
        goto L_018E18;
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x018E02 */
    r->d[0] -= 0xC0u;                                                /* 0x018E06 */
    r->d[0] = (int32_t)r->d[0] >> 3u;                                /* 0x018E0C */
    r->d[0] += 0xC0u;                                                /* 0x018E0E */
    wr32(m, r->a[5] - 0x2954u, r->d[0]);                             /* 0x018E14 */

L_018E18:
    push_long(m, r, 0x018E1Eu);                                      /* 0x018E18 jsr $12b24.l */
    if (Gl_012B24(m, r) < 0)
        return -1;
    push_long(m, r, 0x018E24u);                                      /* 0x018E1E jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2954u, rd32(m, r->a[7]));                    /* 0x018E24 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                   /* 0x018E28 */
    return 0;
}

/* DATA 0x018E2A-0x018E8F: looping scroll commands used by 018DE6. */

/* ROM 0x018E90: Load the second tile stream into layer 1. */
static int sub_018E90(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x018E9Eu: goto L_018E9E;
    default: break;
    }

    r->a[3] = 0x612000u;                                             /* 0x018E90 */
    r->a[2] = 0x18EA4u;                                              /* 0x018E96 */
    push_long(m, r, 0x018E9Eu);                                      /* 0x018E9A jsr $13090(pc) */
    rc = load_strips(m, r, 0);
    if (rc <= 0)
        return rc;

L_018E9E:
    push_long(m, r, 0x018EA4u);                                      /* 0x018E9E jsr $16d0.l */
    return finish_task(m, r);
}

/* DATA 0x018EA4-0x018ECD: tilemap commands loaded at 018E96. */

/* ROM 0x018ECE: Set up the per-line wave effect. */
static int sub_018ECE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x1902Au);                                       /* 0x018ECE */
    push_word(m, r, 1u);                                             /* 0x018ED4 */
    push_long(m, r, 0x018EDEu);                                      /* 0x018ED8 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x018EDE */
    wr8(m, r->a[5] - 0x5CCCu, 0x4Bu);                                /* 0x018EE0 */
    wr8(m, r->a[5] - 0x5CCAu, 0x4Bu);                                /* 0x018EE6 */
    wr8(m, r->a[4] + 0x40u, 0u);                                     /* 0x018EEC */
    wr8(m, r->a[4] + 0x41u, 0u);                                     /* 0x018EF0 */
    push_long(m, r, 0x018EFAu);                                      /* 0x018EF4 jsr $13048.l */
    if (Gl_013048(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x102u);                                /* 0x018EFA */
    r->d[0] = 0x10000u;                                              /* 0x018F00 */
    r->d[1] = set_word(r->d[1], 0x8000u);                            /* 0x018F06 */
    r->a[0] = 0x19094u;                                              /* 0x018F0A */
    push_long(m, r, 0x018F12u);                                      /* 0x018F0E jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x018F12 */
    wr32(m, r->a[4], 0x18F1Cu);                                      /* 0x018F16 */
    return sub_018F1C(m, r);
}

/* ROM 0x018F1C: Update the wave phase and the two line tables. */
static int sub_018F1C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x018F22u);                                      /* 0x018F1C jsr $12b24.l */
    if (Gl_012B24(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F48u, rd16(m, r->a[5] - 0x7F48u) + 8u);     /* 0x018F22 */
    wr16(m, r->a[5] - 0x7F46u, 0u);                                  /* 0x018F28 */
    push_long(m, r, 0x018F32u);                                      /* 0x018F2C jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x40u)); /* 0x018F32 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x41u)); /* 0x018F36 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[5] - 0x7F48u));         /* 0x018F3A */
    r->d[5] = set_word(r->d[5], r->d[5] & 0x1FFu);                   /* 0x018F3E */
    r->d[5] = set_word(r->d[5], r->d[5] - 0x90u);                    /* 0x018F42 */
    r->d[5] = set_word(r->d[5], 0u - r->d[5]);                       /* 0x018F46 */
    r->d[5] = set_word(r->d[5], r->d[5] + 0x40u);                    /* 0x018F48 */
    r->a[2] = rd32(m, r->a[5] - 0x5CC4u);                            /* 0x018F4C */
    r->a[3] = rd32(m, r->a[5] - 0x5CB4u);                            /* 0x018F50 */
    r->d[4] = 0xDu;                                                  /* 0x018F54 */
    r->d[0] = set_word(r->d[0], r->d[5]);                            /* 0x018F56 */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x10u);                    /* 0x018F58 */
    r->d[1] = set_word(r->d[1], 0x3Fu);                              /* 0x018F5C */
    r->d[2] = 0u;                                                    /* 0x018F60 */

L_018F62:
    /* 0x018F62 cmpi.w #$df, d0 */
    if ((uint16_t)r->d[0] > 0xDFu)                                   /* 0x018F66 */
        goto L_018F70;
    wr16(m, r->a[3] + (uint32_t)(int16_t)r->d[0] * 2u, r->d[1]);     /* 0x018F68 */
    wr16(m, r->a[2] + (uint32_t)(int16_t)r->d[0] * 2u, r->d[2]);     /* 0x018F6C */

L_018F70:
    r->d[0] = set_word(r->d[0], r->d[0] + 1u);                       /* 0x018F70 */
    /* 0x018F72 cmp.w d5, d0 */
    if ((int16_t)r->d[0] < (int16_t)r->d[5])                         /* 0x018F74 */
        goto L_018F62;

L_018F76:
    /* 0x018F76 cmpi.w #$df, d5 */
    if ((int16_t)r->d[5] > 0xDF)                                     /* 0x018F7A */
        goto L_018FB0;
    /* 0x018F7C tst.w d5 */
    if ((int16_t)r->d[5] < 0)                                        /* 0x018F7E */
        goto L_018FA6;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[7]);          /* 0x018F80 */
    push_long(m, r, 0x018F88u);                                      /* 0x018F82 jsr $9e4e.l */
    if (sub_009E4E(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> r->d[4]);        /* 0x018F88 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1FFu);                   /* 0x018F8A */
    wr16(m, r->a[2] + (uint32_t)(int16_t)r->d[5] * 2u, r->d[0]);     /* 0x018F8E */
    r->d[0] = set_word(r->d[0], r->d[0] << 4u);                      /* 0x018F92 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + r->d[6]); /* 0x018F94 */
    push_long(m, r, 0x018F9Cu);                                      /* 0x018F96 jsr $9e4e.l */
    if (sub_009E4E(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 8u);             /* 0x018F9C */
    r->d[0] = set_word(r->d[0], r->d[0] | 0x3Fu);                    /* 0x018F9E */
    wr16(m, r->a[3] + (uint32_t)(int16_t)r->d[5] * 2u, r->d[0]);     /* 0x018FA2 */

L_018FA6:
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)(r->d[6] + 0x10u);  /* 0x018FA6 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)(r->d[7] + 6u);     /* 0x018FAA */
    r->d[5] = set_word(r->d[5], r->d[5] + 1u);                       /* 0x018FAC */
    goto L_018F76;                                                   /* 0x018FAE */

L_018FB0:
    wr8(m, r->a[4] + 0x40u, rd8(m, r->a[4] + 0x40u) + 3u);           /* 0x018FB0 */
    wr8(m, r->a[4] + 0x41u, rd8(m, r->a[4] + 0x41u) + 1u);           /* 0x018FB4 */
    /* 0x018FB8 cmpi.l #$19104, $1c(a4) */
    if ((uint32_t)rd32(m, r->a[4] + 0x1Cu) == 0x19104u)              /* 0x018FC0 */
        goto L_018FC4;
    r->a[7] += 4u;                                                   /* 0x018FC2 */
    return 0;

L_018FC4:
    push_long(m, r, 0x18FDEu);                                       /* 0x018FC4 */
    push_word(m, r, 1u);                                             /* 0x018FCA */
    push_long(m, r, 0x018FD4u);                                      /* 0x018FCE jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x018FD4 */
    wr32(m, r->a[4], 0x18FDCu);                                      /* 0x018FD6 */
    return sub_018FDC(m, r);
}

/* ROM 0x018FDC: Idle layer after the wave. */
static int sub_018FDC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                   /* 0x018FDC */
    return 0;
}

/* ROM 0x018FDE: Clear the tilemap and release layer 2. */
static int sub_018FDE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x018FEAu: goto L_018FEA;
    case 0x018FF4u: goto L_018FF4;
    case 0x019006u: goto L_019006;
    case 0x01901Eu: goto L_01901E;
    default: break;
    }

    r->a[0] = 0x614000u;                                             /* 0x018FDE */
    push_long(m, r, 0x018FEAu);                                      /* 0x018FE4 jsr $13414.l */
    return clear_strip(m, r, 0);

L_018FEA:
    push_word(m, r, 1u);                                             /* 0x018FEA */
    push_long(m, r, 0x018FF4u);                                      /* 0x018FEE jsr $14f2.l */
    return Gl_0014F2(m, r);

L_018FF4:
    r->a[7] += 2u;                                                   /* 0x018FF4 */
    wr8(m, r->a[5] - 0x5CCCu, 0xFu);                                 /* 0x018FF6 */
    push_word(m, r, 1u);                                             /* 0x018FFC */
    push_long(m, r, 0x019006u);                                      /* 0x019000 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019006:
    r->a[7] += 2u;                                                   /* 0x019006 */
    wr8(m, r->a[5] - 0x5CCAu, 0xFu);                                 /* 0x019008 */
    push_long(m, r, 0x019014u);                                      /* 0x01900E jsr $13048.l */
    if (Gl_013048(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x019014 */
    push_long(m, r, 0x01901Eu);                                      /* 0x019018 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01901E:
    r->a[7] += 2u;                                                   /* 0x01901E */
    wr32(m, r->a[5] - 0x4324u, 0u);                                  /* 0x019020 */
    push_long(m, r, 0x01902Au);                                      /* 0x019024 jsr $16d0.l */
    return finish_task(m, r);
}

/* ROM 0x01902A: Initialize both buffers of the two line tables. */
static int sub_01902A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x019034u: goto L_019034;
    case 0x01904Cu: goto L_01904C;
    case 0x019064u: goto L_019064;
    case 0x01907Eu: goto L_01907E;
    default: break;
    }

    push_word(m, r, 1u);                                             /* 0x01902A */
    push_long(m, r, 0x019034u);                                      /* 0x01902E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019034:
    r->a[7] += 2u;                                                   /* 0x019034 */
    r->d[0] = 0u;                                                    /* 0x019036 */
    r->a[0] = rd32(m, r->a[5] - 0x5CC4u);                            /* 0x019038 */
    push_long(m, r, 0x019042u);                                      /* 0x01903C jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x019042 */
    push_long(m, r, 0x01904Cu);                                      /* 0x019046 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01904C:
    r->a[7] += 2u;                                                   /* 0x01904C */
    r->d[0] = 0u;                                                    /* 0x01904E */
    r->a[0] = rd32(m, r->a[5] - 0x5CC4u);                            /* 0x019050 */
    push_long(m, r, 0x01905Au);                                      /* 0x019054 jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01905A */
    push_long(m, r, 0x019064u);                                      /* 0x01905E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019064:
    r->a[7] += 2u;                                                   /* 0x019064 */
    r->d[0] = set_word(r->d[0], 0x3Fu);                              /* 0x019066 */
    r->a[0] = rd32(m, r->a[5] - 0x5CB4u);                            /* 0x01906A */
    push_long(m, r, 0x019074u);                                      /* 0x01906E jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x019074 */
    push_long(m, r, 0x01907Eu);                                      /* 0x019078 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01907E:
    r->a[7] += 2u;                                                   /* 0x01907E */
    r->d[0] = set_word(r->d[0], 0x3Fu);                              /* 0x019080 */
    r->a[0] = rd32(m, r->a[5] - 0x5CB4u);                            /* 0x019084 */
    push_long(m, r, 0x01908Eu);                                      /* 0x019088 jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;
    push_long(m, r, 0x019094u);                                      /* 0x01908E jsr $16d0.l */
    return finish_task(m, r);
}

/* DATA 0x019094-0x019105: wave tile stream ending in 8002 at 019104. */

/* ROM 0x019106: Initialize layer 3. */
static int sub_019106(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01910Cu);                                      /* 0x019106 jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x102u);                                /* 0x01910C */
    r->d[0] = 0x10000u;                                              /* 0x019112 */
    r->d[1] = set_word(r->d[1], 0x8000u);                            /* 0x019118 */
    r->a[0] = 0x19148u;                                              /* 0x01911C */
    push_long(m, r, 0x019124u);                                      /* 0x019120 jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x019124 */
    wr32(m, r->a[4], 0x1912Eu);                                      /* 0x019128 */
    return sub_01912E(m, r);
}

/* ROM 0x01912E: Update the vertical scroll and tile stream. */
static int sub_01912E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x019134u);                                      /* 0x01912E jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F40u, rd16(m, r->a[5] - 0x7F40u) + 8u);     /* 0x019134 */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) + 8u);         /* 0x01913A */
    push_long(m, r, 0x019146u);                                      /* 0x019140 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x019146 */
    return 0;
}

/* DATA 0x019148-0x0191EF: layer 3 scroll commands and loop pointer. */

/* ROM 0x0191F0: Initialize layer 0. */
static int sub_0191F0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0191F6u);                                      /* 0x0191F0 jsr $13000.l */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x101u);                                /* 0x0191F6 */
    r->d[0] = 0u;                                                    /* 0x0191FC */
    r->d[1] = set_word(r->d[1], 0u);                                 /* 0x0191FE */
    r->a[0] = 0x19224u;                                              /* 0x019202 */
    push_long(m, r, 0x01920Au);                                      /* 0x019206 jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x19210u);                                      /* 0x01920A */
    return sub_019210(m, r);
}

/* ROM 0x019210: Scroll layer handler. */
static int sub_019210(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x019216u);                                      /* 0x019210 jsr $12b24.l */
    if (Gl_012B24(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F58u, rd16(m, r->a[5] - 0x7F58u) + 8u);     /* 0x019216 */
    push_long(m, r, 0x019222u);                                      /* 0x01921C jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x019222 */
    return 0;
}

/* DATA 0x019224-0x01937D: layer 0 scroll commands and loop pointer. */

/* ROM 0x01937E: Initialize the perspective strip. */
static int sub_01937E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x1947Au);                                       /* 0x01937E */
    push_word(m, r, 1u);                                             /* 0x019384 */
    push_long(m, r, 0x01938Eu);                                      /* 0x019388 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01938E */
    r->d[0] = 0u;                                                    /* 0x019390 */
    wr32(m, r->a[4] + 8u, r->d[0]);                                  /* 0x019392 */
    wr32(m, r->a[4] + 0xCu, r->d[0]);                                /* 0x019396 */
    wr32(m, r->a[4] + 0x10u, 0xF0000u);                              /* 0x01939A */
    wr16(m, r->a[4] + 0x14u, 0xF000u);                               /* 0x0193A2 */
    wr16(m, r->a[4] + 0x16u, 0x110u);                                /* 0x0193A8 */
    push_long(m, r, 0x0193B4u);                                      /* 0x0193AE jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr32(m, r->a[4] + 0x50u, 0x400000u);                             /* 0x0193B4 */
    wr32(m, r->a[4] + 0x40u, 0x1400000u);                            /* 0x0193BC */
    wr32(m, r->a[4] + 0x44u, 0xBF00000u);                            /* 0x0193C4 */
    wr32(m, r->a[4], 0x193D2u);                                      /* 0x0193CC */
    return sub_0193D2(m, r);
}

/* ROM 0x0193D2: Project the two rotating endpoints into line RAM. */
static int sub_0193D2(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x50u, rd32(m, r->a[4] + 0x50u) - 0x1800u);    /* 0x0193D2 */
    if ((int32_t)rd32(m, r->a[4] + 0x50u) >= 0)                      /* 0x0193DA */
        goto L_0193E0;
    wr32(m, r->a[4] + 0x50u, 0u);                                    /* 0x0193DC */

L_0193E0:
    r->d[0] = rd32(m, r->a[5] - 0x2950u);                            /* 0x0193E0 */
    r->d[0] <<= 8u;                                                  /* 0x0193E4 */
    wr32(m, r->a[4] + 0x44u, rd32(m, r->a[4] + 0x44u) - r->d[0]);    /* 0x0193E6 */
    r->d[0] = rd32(m, r->a[5] - 0x3D08u);                            /* 0x0193EA */
    r->d[0] <<= 8u;                                                  /* 0x0193EE */
    wr32(m, r->a[4] + 0x40u, rd32(m, r->a[4] + 0x40u) - r->d[0]);    /* 0x0193F0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x50u));           /* 0x0193F4 */
    push_long(m, r, 0x0193FEu);                                      /* 0x0193F8 jsr $a454.l */
    if (Gl_00A454(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x0193FE */
    r->d[0] = (int32_t)r->d[0] >> 3u;                                /* 0x019400 */
    r->d[4] = r->d[0];                                               /* 0x019402 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x50u));           /* 0x019404 */
    push_long(m, r, 0x01940Eu);                                      /* 0x019408 jsr $a3f6.l */
    if (Gl_00A3F6(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x01940E */
    r->d[0] = (int32_t)r->d[0] >> 3u;                                /* 0x019410 */
    r->d[5] = r->d[0];                                               /* 0x019412 */
    wr32(m, r->a[5] - 0x7F3Cu, rd32(m, r->a[4] + 0x38u));            /* 0x019414 */
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x01941A */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x01941E */
    r->d[0] = set_word(r->d[0], 0u);                                 /* 0x019420 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] / 0x1000);                 /* 0x019422 */
    wr32(m, r->a[4] + 0x38u, rd32(m, r->a[4] + 0x38u) + r->d[0]);    /* 0x01942A */
    /* 0x01942E cmpi.w #$140, $38(a4) */
    if ((int16_t)rd16(m, r->a[4] + 0x38u) < 0x140)                   /* 0x019434 */
        goto L_01943C;
    wr16(m, r->a[4] + 0x38u, rd16(m, r->a[4] + 0x38u) - 0x140u);     /* 0x019436 */

L_01943C:
    push_long(m, r, r->a[4]);                                        /* 0x01943C */
    r->d[0] = rd32(m, r->a[4] + 0x40u);                              /* 0x01943E */
    r->d[2] = r->d[0];                                               /* 0x019442 */
    r->d[1] = rd32(m, r->a[4] + 0x44u);                              /* 0x019444 */
    r->d[3] = r->d[1];                                               /* 0x019448 */
    r->d[0] -= r->d[4];                                              /* 0x01944A */
    r->d[1] += r->d[5];                                              /* 0x01944C */
    r->d[2] += r->d[4];                                              /* 0x01944E */
    r->d[3] -= r->d[5];                                              /* 0x019450 */
    r->d[4] = 0u;                                                    /* 0x019452 */
    r->d[5] = 0u;                                                    /* 0x019454 */
    r->d[6] = 4u;                                                    /* 0x019456 */
    r->d[7] = 0x100u;                                                /* 0x019458 */
    r->a[1] = 0x4028C0u;                                             /* 0x01945E */
    push_long(m, r, 0x01946Au);                                      /* 0x019464 jsr $dcc6.l */
    if (Gl_00DCC6(m, r) < 0)
        return -1;
    r->a[4] = 0x4028C0u;                                             /* 0x01946A */
    push_long(m, r, 0x019476u);                                      /* 0x019470 jsr $f4e0.l */
    if (sub_00F4E0(m, r) < 0)
        return -1;
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x019476 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                   /* 0x019478 */
    return 0;
}

/* ROM 0x01947A: Fade the palette and clear three tilemaps. */
static int sub_01947A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x019484u: goto L_019484;
    case 0x019496u: goto L_019496;
    case 0x0194D0u: goto L_0194D0;
    case 0x0194DEu: goto L_0194DE;
    case 0x0194EAu: goto L_0194EA;
    case 0x0194F6u: goto L_0194F6;
    case 0x019500u: goto L_019500;
    default: break;
    }

    push_word(m, r, 1u);                                             /* 0x01947A */
    push_long(m, r, 0x019484u);                                      /* 0x01947E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019484:
    r->a[7] += 2u;                                                   /* 0x019484 */
    r->d[1] = 0x1Eu;                                                 /* 0x019486 */
    r->d[7] = set_word(r->d[7], 0xFEu);                              /* 0x019488 */

L_01948C:
    push_word(m, r, 1u);                                             /* 0x01948C */
    push_long(m, r, 0x019496u);                                      /* 0x019490 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019496:
    r->a[7] += 2u;                                                   /* 0x019496 */
    r->d[2] = 1u;                                                    /* 0x019498 */
    r->d[0] = set_word(r->d[0], 0x2A84u);                            /* 0x01949A */
    r->a[0] = 0x1813Eu;                                              /* 0x01949E */
    push_long(m, r, 0x0194A8u);                                      /* 0x0194A2 jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0)
        return -1;
    r->d[2] = 1u;                                                    /* 0x0194A8 */
    r->d[0] = set_word(r->d[0], 0x2404u);                            /* 0x0194AA */
    push_long(m, r, 0x0194B4u);                                      /* 0x0194AE jsr $2d44.l */
    if (Gl_002D44(m, r) < 0)
        return -1;
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                       /* 0x0194B4 */
    if ((int16_t)r->d[7] >= 0)                                       /* 0x0194B6 */
        goto L_01948C;
    wr16(m, r->a[5] - 0x7F1Au, 0x5008u);                             /* 0x0194B8 */
    wr8(m, r->a[5] - 0x5CD0u, 0u);                                   /* 0x0194BE */
    wr32(m, r->a[5] - 0x4324u, 0u);                                  /* 0x0194C2 */
    push_word(m, r, 1u);                                             /* 0x0194C6 */
    push_long(m, r, 0x0194D0u);                                      /* 0x0194CA jsr $14f2.l */
    return Gl_0014F2(m, r);

L_0194D0:
    r->a[7] += 2u;                                                   /* 0x0194D0 */
    r->a[0] = 0x610000u;                                             /* 0x0194D2 */
    push_long(m, r, 0x0194DEu);                                      /* 0x0194D8 jsr $13414.l */
    return clear_strip(m, r, 0);

L_0194DE:
    r->a[0] = 0x612000u;                                             /* 0x0194DE */
    push_long(m, r, 0x0194EAu);                                      /* 0x0194E4 jsr $13414.l */
    return clear_strip(m, r, 0);

L_0194EA:
    r->a[0] = 0x614000u;                                             /* 0x0194EA */
    push_long(m, r, 0x0194F6u);                                      /* 0x0194F0 jsr $13414.l */
    return clear_strip(m, r, 0);

L_0194F6:
    push_word(m, r, 1u);                                             /* 0x0194F6 */
    push_long(m, r, 0x019500u);                                      /* 0x0194FA jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019500:
    r->a[7] += 2u;                                                   /* 0x019500 */
    push_long(m, r, 0x019508u);                                      /* 0x019502 jsr $13000.l */
    if (Gl_013000(m, r) < 0)
        return -1;
    push_long(m, r, 0x01950Eu);                                      /* 0x019508 jsr $13024.l */
    if (Gl_013024(m, r) < 0)
        return -1;
    push_long(m, r, 0x019514u);                                      /* 0x01950E jsr $13048.l */
    if (Gl_013048(m, r) < 0)
        return -1;
    push_long(m, r, 0x01951Au);                                      /* 0x019514 jsr $16d0.l */
    return finish_task(m, r);
}

/* ROM 0x01951A: Start layer 0 with a variable scroll rate. */
static int sub_01951A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x1960Eu);                                       /* 0x01951A */
    push_word(m, r, 1u);                                             /* 0x019520 */
    push_long(m, r, 0x01952Au);                                      /* 0x019524 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01952A */
    push_long(m, r, 0x019532u);                                      /* 0x01952C jsr $13000.l */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x019532 */
    r->d[0] = 0x30000u;                                              /* 0x019538 */
    r->d[1] = set_word(r->d[1], 0xC000u);                            /* 0x01953E */
    r->a[0] = 0x19572u;                                              /* 0x019542 */
    push_long(m, r, 0x01954Au);                                      /* 0x019546 jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x01954A */
    wr32(m, r->a[4], 0x19554u);                                      /* 0x01954E */
    return sub_019554(m, r);
}

/* ROM 0x019554: Track the layer 3 accumulator. */
static int sub_019554(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[5] - 0x40E0u);                            /* 0x019554 */
    r->d[0] = (int32_t)r->d[0] >> 8u;                                /* 0x019558 */
    wr32(m, r->a[4] + 0x10u, r->d[0]);                               /* 0x01955A */
    push_long(m, r, 0x019564u);                                      /* 0x01955E jsr $12b24.l */
    if (Gl_012B24(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F58u, rd16(m, r->a[5] - 0x7F58u) + 8u);     /* 0x019564 */
    push_long(m, r, 0x019570u);                                      /* 0x01956A jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x019570 */
    return 0;
}

/* DATA 0x019572-0x01960D: variable-rate tile stream and loop pointer. */

/* ROM 0x01960E: Load the tiles and blend the palette over 128 frames. */
static int sub_01960E(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x01961Cu: goto L_01961C;
    case 0x01962Cu: goto L_01962C;
    default: break;
    }

    r->a[3] = 0x610000u;                                             /* 0x01960E */
    r->a[2] = 0x1965Au;                                              /* 0x019614 */
    push_long(m, r, 0x01961Cu);                                      /* 0x019618 jsr $13090(pc) */
    rc = load_strips(m, r, 0);
    if (rc <= 0)
        return rc;

L_01961C:
    r->d[1] = 0x1Eu;                                                 /* 0x01961C */
    r->d[7] = set_word(r->d[7], 0x7Fu);                              /* 0x01961E */

L_019622:
    push_word(m, r, 1u);                                             /* 0x019622 */
    push_long(m, r, 0x01962Cu);                                      /* 0x019626 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01962C:
    r->a[7] += 2u;                                                   /* 0x01962C */
    r->d[2] = 2u;                                                    /* 0x01962E */
    r->d[0] = set_word(r->d[0], 0x2984u);                            /* 0x019630 */
    r->a[0] = 0x18100u;                                              /* 0x019634 */
    push_long(m, r, 0x01963Eu);                                      /* 0x019638 jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0)
        return -1;
    r->d[2] = 2u;                                                    /* 0x01963E */
    r->d[0] = set_word(r->d[0], 0x2A84u);                            /* 0x019640 */
    push_long(m, r, 0x01964Au);                                      /* 0x019644 jsr $2d44.l */
    if (Gl_002D44(m, r) < 0)
        return -1;
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                       /* 0x01964A */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_019622;
    wr16(m, r->a[5] - 0x7F18u, 0x5008u);                             /* 0x01964E */
    push_long(m, r, 0x01965Au);                                      /* 0x019654 jsr $16d0.l */
    return finish_task(m, r);
}

/* DATA 0x01965A-0x019683: tilemap commands loaded at 019614. */

/* ROM 0x019684: Initialize the distant layer. */
static int sub_019684(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x203u);                                /* 0x019684 */
    r->d[0] = 0x8000u;                                               /* 0x01968A */
    r->d[1] = set_word(r->d[1], 0x5556u);                            /* 0x019690 */
    r->a[0] = 0x19764u;                                              /* 0x019694 */
    push_long(m, r, 0x01969Cu);                                      /* 0x019698 jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    push_long(m, r, 0x0196A2u);                                      /* 0x01969C jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x0196A2 */
    wr32(m, r->a[4], 0x196ACu);                                      /* 0x0196A6 */
    return sub_0196AC(m, r);
}

/* ROM 0x0196AC: Advance the distant layer and select its next tile sequence. */
static int sub_0196AC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0196B2u);                                      /* 0x0196AC jsr $12c04.l */
    if (Gl_012C04(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x7F3Cu, rd32(m, r->a[4] + 0x38u));            /* 0x0196B2 */
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x0196B8 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x0196BC */
    r->d[0] = set_word(r->d[0], 0u);                                 /* 0x0196BE */
    r->d[0] = (uint32_t)((int32_t)r->d[0] / 0x180);                  /* 0x0196C0 */
    wr32(m, r->a[4] + 0x38u, rd32(m, r->a[4] + 0x38u) + r->d[0]);    /* 0x0196C8 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x38u));           /* 0x0196CC */
    wr16(m, r->a[4] + 0x34u, r->d[0]);                               /* 0x0196D0 */
    wr16(m, r->a[4] + 0x18u, r->d[0]);                               /* 0x0196D4 */
    wr16(m, r->a[5] - 0x7F40u, rd16(m, r->a[5] - 0x7F40u) + 8u);     /* 0x0196D8 */
    push_long(m, r, 0x0196E4u);                                      /* 0x0196DE jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    /* 0x0196E4 cmpi.l #$d49a8, ([$1c, a4], $4) */
    if ((uint32_t)rd32(m, rd32(m, r->a[4] + 0x1Cu) + 4u) != 0xD49A8u) /* 0x0196F0 */
        goto L_01970A;
    /* 0x0196F2 tst.w -$5ce2(a5) */
    if ((int16_t)rd16(m, r->a[5] - 0x5CE2u) >= 0)                    /* 0x0196F6 */
        goto L_019702;
    wr32(m, r->a[4] + 0x1Cu, 0x197E2u);                              /* 0x0196F8 */
    goto L_01970A;                                                   /* 0x019700 */

L_019702:
    wr32(m, r->a[4] + 0x1Cu, 0x197B2u);                              /* 0x019702 */

L_01970A:
    /* 0x01970A cmpi.l #$198a8, $1c(a4) */
    if ((uint32_t)rd32(m, r->a[4] + 0x1Cu) == 0x198A8u)              /* 0x019712 */
        return sub_019716(m, r);
    return sub_019714(m, r);
}

/* ROM 0x019714: Return from the distant layer. */
static int sub_019714(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                   /* 0x019714 */
    return 0;
}

/* ROM 0x019716: Schedule the distant layer cleanup. */
static int sub_019716(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x19730u);                                       /* 0x019716 */
    push_word(m, r, 1u);                                             /* 0x01971C */
    push_long(m, r, 0x019726u);                                      /* 0x019720 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x019726 */
    wr32(m, r->a[4], 0x1972Eu);                                      /* 0x019728 */
    return sub_01972E(m, r);
}

/* ROM 0x01972E: Idle distant layer. */
static int sub_01972E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                   /* 0x01972E */
    return 0;
}

/* ROM 0x019730: Clear layer 3 and remove its handler. */
static int sub_019730(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x01973Cu: goto L_01973C;
    case 0x019746u: goto L_019746;
    case 0x019758u: goto L_019758;
    default: break;
    }

    r->a[0] = 0x616000u;                                             /* 0x019730 */
    push_long(m, r, 0x01973Cu);                                      /* 0x019736 jsr $13414.l */
    return clear_strip(m, r, 0);

L_01973C:
    push_word(m, r, 1u);                                             /* 0x01973C */
    push_long(m, r, 0x019746u);                                      /* 0x019740 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019746:
    r->a[7] += 2u;                                                   /* 0x019746 */
    push_long(m, r, 0x01974Eu);                                      /* 0x019748 jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01974E */
    push_long(m, r, 0x019758u);                                      /* 0x019752 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019758:
    r->a[7] += 2u;                                                   /* 0x019758 */
    wr32(m, r->a[5] - 0x4124u, 0u);                                  /* 0x01975A */
    push_long(m, r, 0x019764u);                                      /* 0x01975E jsr $16d0.l */
    return finish_task(m, r);
}

/* DATA 0x019764-0x0198A9: distant layer stream with alternate paths at 0197B2 and 0197E2. */

/* ROM 0x0198AA: Start the distant layer at the middle of its sequence. */
static int sub_0198AA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x198F6u);                                       /* 0x0198AA */
    push_word(m, r, 1u);                                             /* 0x0198B0 */
    push_long(m, r, 0x0198BAu);                                      /* 0x0198B4 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0198BA */
    wr16(m, r->a[4] + 0x16u, 0x203u);                                /* 0x0198BC */
    r->d[0] = 0x8000u;                                               /* 0x0198C2 */
    r->d[1] = set_word(r->d[1], 0x5556u);                            /* 0x0198C8 */
    r->a[0] = 0x198E8u;                                              /* 0x0198CC */
    push_long(m, r, 0x0198D4u);                                      /* 0x0198D0 jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    push_long(m, r, 0x0198DAu);                                      /* 0x0198D4 jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x0198DA */
    wr32(m, r->a[4], 0x196ACu);                                      /* 0x0198DE */
    return sub_0196AC(m, r);                                         /* 0x0198E4 */
}

/* DATA 0x0198E8-0x0198F5: first strip and jump to 0197E2. */

/* ROM 0x0198F6: Load the distant tilemap. */
static int sub_0198F6(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x019904u: goto L_019904;
    default: break;
    }

    r->a[3] = 0x616000u;                                             /* 0x0198F6 */
    r->a[2] = 0x1990Au;                                              /* 0x0198FC */
    push_long(m, r, 0x019904u);                                      /* 0x019900 jsr $13090(pc) */
    rc = load_strips(m, r, 0);
    if (rc <= 0)
        return rc;

L_019904:
    push_long(m, r, 0x01990Au);                                      /* 0x019904 jsr $16d0.l */
    return finish_task(m, r);
}

/* DATA 0x01990A-0x019933: tilemap commands loaded at 0198FC. */

/* ROM 0x019934: Initialize the middle layer. */
static int sub_019934(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x205u);                                /* 0x019934 */
    r->d[0] = 0x18000u;                                              /* 0x01993A */
    r->d[1] = set_word(r->d[1], 0x999Au);                            /* 0x019940 */
    r->a[0] = 0x199EEu;                                              /* 0x019944 */
    push_long(m, r, 0x01994Cu);                                      /* 0x019948 jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    push_long(m, r, 0x019952u);                                      /* 0x01994C jsr $13000.l */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x019952 */
    wr32(m, r->a[4], 0x1995Cu);                                      /* 0x019956 */
    return sub_01995C(m, r);
}

/* ROM 0x01995C: Advance the middle layer and schedule its cleanup. */
static int sub_01995C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x019962u);                                      /* 0x01995C jsr $12c04.l */
    if (Gl_012C04(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x7F54u, rd32(m, r->a[4] + 0x38u));            /* 0x019962 */
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x019968 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x01996C */
    r->d[0] = set_word(r->d[0], 0u);                                 /* 0x01996E */
    r->d[0] = (uint32_t)((int32_t)r->d[0] / 0x280);                  /* 0x019970 */
    wr32(m, r->a[4] + 0x38u, rd32(m, r->a[4] + 0x38u) + r->d[0]);    /* 0x019978 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x38u));           /* 0x01997C */
    wr16(m, r->a[4] + 0x34u, r->d[0]);                               /* 0x019980 */
    wr16(m, r->a[4] + 0x18u, r->d[0]);                               /* 0x019984 */
    wr16(m, r->a[5] - 0x7F58u, rd16(m, r->a[5] - 0x7F58u) + 8u);     /* 0x019988 */
    push_long(m, r, 0x019994u);                                      /* 0x01998E jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    /* 0x019994 cmpi.l #$19a74, $1c(a4) */
    if ((uint32_t)rd32(m, r->a[4] + 0x1Cu) == 0x19A74u)              /* 0x01999C */
        goto L_0199A0;
    r->a[7] += 4u;                                                   /* 0x01999E */
    return 0;

L_0199A0:
    push_long(m, r, 0x199BAu);                                       /* 0x0199A0 */
    push_word(m, r, 1u);                                             /* 0x0199A6 */
    push_long(m, r, 0x0199B0u);                                      /* 0x0199AA jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0199B0 */
    wr32(m, r->a[4], 0x199B8u);                                      /* 0x0199B2 */
    return sub_0199B8(m, r);
}

/* ROM 0x0199B8: Idle middle layer. */
static int sub_0199B8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                   /* 0x0199B8 */
    return 0;
}

/* ROM 0x0199BA: Clear layer 0 and remove its handler. */
static int sub_0199BA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0199C6u: goto L_0199C6;
    case 0x0199D0u: goto L_0199D0;
    case 0x0199E2u: goto L_0199E2;
    default: break;
    }

    r->a[0] = 0x610000u;                                             /* 0x0199BA */
    push_long(m, r, 0x0199C6u);                                      /* 0x0199C0 jsr $13414.l */
    return clear_strip(m, r, 0);

L_0199C6:
    push_word(m, r, 1u);                                             /* 0x0199C6 */
    push_long(m, r, 0x0199D0u);                                      /* 0x0199CA jsr $14f2.l */
    return Gl_0014F2(m, r);

L_0199D0:
    r->a[7] += 2u;                                                   /* 0x0199D0 */
    push_long(m, r, 0x0199D8u);                                      /* 0x0199D2 jsr $13000.l */
    if (Gl_013000(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x0199D8 */
    push_long(m, r, 0x0199E2u);                                      /* 0x0199DC jsr $14f2.l */
    return Gl_0014F2(m, r);

L_0199E2:
    r->a[7] += 2u;                                                   /* 0x0199E2 */
    wr32(m, r->a[5] - 0x4724u, 0u);                                  /* 0x0199E4 */
    push_long(m, r, 0x0199EEu);                                      /* 0x0199E8 jsr $16d0.l */
    return finish_task(m, r);
}

/* DATA 0x0199EE-0x019A75: middle layer scroll commands ending in 8002. */

/* ROM 0x019A76: Initialize the foreground. */
static int sub_019A76(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x019A76 */
    r->d[0] = 0x30000u;                                              /* 0x019A7C */
    r->d[1] = set_word(r->d[1], 0xC000u);                            /* 0x019A82 */
    r->a[0] = 0x19B30u;                                              /* 0x019A86 */
    push_long(m, r, 0x019A8Eu);                                      /* 0x019A8A jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    push_long(m, r, 0x019A94u);                                      /* 0x019A8E jsr $13048.l */
    if (Gl_013048(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x019A94 */
    wr32(m, r->a[4], 0x19A9Eu);                                      /* 0x019A98 */
    return sub_019A9E(m, r);
}

/* ROM 0x019A9E: Advance the foreground and schedule its cleanup. */
static int sub_019A9E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x019AA4u);                                      /* 0x019A9E jsr $12c04.l */
    if (Gl_012C04(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x7F44u, rd32(m, r->a[4] + 0x38u));            /* 0x019AA4 */
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x019AAA */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x019AAE */
    r->d[0] = set_word(r->d[0], 0u);                                 /* 0x019AB0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] / 0x400);                  /* 0x019AB2 */
    wr32(m, r->a[4] + 0x38u, rd32(m, r->a[4] + 0x38u) + r->d[0]);    /* 0x019ABA */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x38u));           /* 0x019ABE */
    wr16(m, r->a[4] + 0x34u, r->d[0]);                               /* 0x019AC2 */
    wr16(m, r->a[4] + 0x18u, r->d[0]);                               /* 0x019AC6 */
    wr16(m, r->a[5] - 0x7F48u, rd16(m, r->a[5] - 0x7F48u) + 8u);     /* 0x019ACA */
    push_long(m, r, 0x019AD6u);                                      /* 0x019AD0 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    /* 0x019AD6 cmpi.l #$19ba4, $1c(a4) */
    if ((uint32_t)rd32(m, r->a[4] + 0x1Cu) == 0x19BA4u)              /* 0x019ADE */
        goto L_019AE2;
    r->a[7] += 4u;                                                   /* 0x019AE0 */
    return 0;

L_019AE2:
    push_long(m, r, 0x19AFCu);                                       /* 0x019AE2 */
    push_word(m, r, 1u);                                             /* 0x019AE8 */
    push_long(m, r, 0x019AF2u);                                      /* 0x019AEC jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x019AF2 */
    wr32(m, r->a[4], 0x19AFAu);                                      /* 0x019AF4 */
    return sub_019AFA(m, r);
}

/* ROM 0x019AFA: Idle foreground. */
static int sub_019AFA(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                   /* 0x019AFA */
    return 0;
}

/* ROM 0x019AFC: Clear layer 2 and remove its handler. */
static int sub_019AFC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x019B08u: goto L_019B08;
    case 0x019B12u: goto L_019B12;
    case 0x019B24u: goto L_019B24;
    default: break;
    }

    r->a[0] = 0x614000u;                                             /* 0x019AFC */
    push_long(m, r, 0x019B08u);                                      /* 0x019B02 jsr $13414.l */
    return clear_strip(m, r, 0);

L_019B08:
    push_word(m, r, 1u);                                             /* 0x019B08 */
    push_long(m, r, 0x019B12u);                                      /* 0x019B0C jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019B12:
    r->a[7] += 2u;                                                   /* 0x019B12 */
    push_long(m, r, 0x019B1Au);                                      /* 0x019B14 jsr $13048.l */
    if (Gl_013048(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x019B1A */
    push_long(m, r, 0x019B24u);                                      /* 0x019B1E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019B24:
    r->a[7] += 2u;                                                   /* 0x019B24 */
    wr32(m, r->a[5] - 0x4324u, 0u);                                  /* 0x019B26 */
    push_long(m, r, 0x019B30u);                                      /* 0x019B2A jsr $16d0.l */
    return finish_task(m, r);
}

/* DATA 0x019B30-0x019BA5: foreground scroll commands ending in 8002. */

/* ROM 0x019BA6: Start the alternate middle layer sequence. */
static int sub_019BA6(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x205u);                                /* 0x019BA6 */
    r->d[0] = 0x18000u;                                              /* 0x019BAC */
    r->d[1] = set_word(r->d[1], 0x999Au);                            /* 0x019BB2 */
    r->a[0] = 0x19BD2u;                                              /* 0x019BB6 */
    push_long(m, r, 0x019BBEu);                                      /* 0x019BBA jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    push_long(m, r, 0x019BC4u);                                      /* 0x019BBE jsr $13000.l */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x019BC4 */
    wr32(m, r->a[4], 0x1995Cu);                                      /* 0x019BC8 */
    return sub_01995C(m, r);                                         /* 0x019BCE */
}

/* DATA 0x019BD2-0x019C73: alternate middle layer stream with jump to 019A74. */

/* ROM 0x019C74: Start the alternate foreground sequence. */
static int sub_019C74(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x019C74 */
    r->d[0] = 0x30000u;                                              /* 0x019C7A */
    r->d[1] = set_word(r->d[1], 0xC000u);                            /* 0x019C80 */
    r->a[0] = 0x19CA0u;                                              /* 0x019C84 */
    push_long(m, r, 0x019C8Cu);                                      /* 0x019C88 jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    push_long(m, r, 0x019C92u);                                      /* 0x019C8C jsr $13048.l */
    if (Gl_013048(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x019C92 */
    wr32(m, r->a[4], 0x19A9Eu);                                      /* 0x019C96 */
    return sub_019A9E(m, r);                                         /* 0x019C9C */
}

/* DATA 0x019CA0-0x019D19: alternate foreground stream with jump to 019BA4. */

/* ROM 0x019D1A: Scroll layer handler. */
static int sub_019D1A(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x407u);                                /* 0x019D1A */
    r->d[0] = 0x8000u;                                               /* 0x019D20 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x6DB7u));                /* 0x019D26 */
    r->a[0] = 0x19E28u;                                              /* 0x019D2A */
    push_long(m, r, 0x019D32u);                                      /* 0x019D2E jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    push_long(m, r, 0x019D38u);                                      /* 0x019D32 jsr $13048.l */
    if (Gl_013048(m, r) < 0)
        return -1;
    wr32(m, r->a[4] + 0x44u, 0u);                                    /* 0x019D38 */
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x019D3C */
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x019D40 */
    wr32(m, r->a[4], 0x19D4Au);                                      /* 0x019D44 */
    return sub_019D4A(m, r);
}

/* ROM 0x019D4A: Scroll layer handler. */
static int sub_019D4A(const f3mem_t *m, f3regs_t *r)
{
    if (rd32(m, r->a[4] + 0x10u) != 0xC000u)                         /* 0x019D4A..0x019D52 */
        goto L_019D5C;
    if ((int16_t)rd16(m, r->a[5] - 0x5CE4u) < 0)                     /* 0x019D54..0x019D58 */
        goto L_019E02;

L_019D5C:
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE2u) != (uint16_t)1u)        /* 0x019D5C..0x019D62 */
        return sub_019DB8(m, r);
    r->d[2] = rd32(m, r->a[4] + 0x10u);                              /* 0x019D64 */
    if (r->d[2] == 0xC000u)                                          /* 0x019D68..0x019D6E */
        return sub_019DB8(m, r);
    if ((int32_t)r->d[2] >= (int32_t)0xB000u)                        /* 0x019D70..0x019D76 */
        goto L_019D8A;
    r->d[0] = rd32(m, r->a[4] + 0x40u);                              /* 0x019D78 */
    r->d[0] += 1u;                                                   /* 0x019D7C */
    if ((int32_t)r->d[0] <= (int32_t)0x40u)                          /* 0x019D7E..0x019D84 */
        goto L_019D9E;
    r->d[0] = 0x40u;                                                 /* 0x019D86 */
    goto L_019D9E;                                                   /* 0x019D88 */

L_019D8A:
    r->d[0] = 0xC000u;                                               /* 0x019D8A */
    r->d[0] -= r->d[2];                                              /* 0x019D90 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6u);                    /* 0x019D92 */
    if ((int32_t)r->d[0] >= (int32_t)8u)                             /* 0x019D94..0x019D9A */
        goto L_019D9E;
    r->d[0] = 8u;                                                    /* 0x019D9C */

L_019D9E:
    wr32(m, r->a[4] + 0x40u, r->d[0]);                               /* 0x019D9E */
    wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + r->d[0]);    /* 0x019DA2 */
    if ((int32_t)rd32(m, r->a[4] + 0x10u) < (int32_t)0xC000u)        /* 0x019DA6..0x019DAE */
        return sub_019DB8(m, r);
    wr32(m, r->a[4] + 0x10u, 0xC000u);                               /* 0x019DB0 */
    return sub_019DB8(m, r);

L_019E02:
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x019E02 */
    wr32(m, r->a[4], 0x19E0Cu);                                      /* 0x019E06 */
    return sub_019E0C(m, r);
}

/* ROM 0x019DB8: Shared layer update. */
static int sub_019DB8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, rd32(m, r->a[5] - 0x2954u));                     /* 0x019DB8 */
    wr32(m, r->a[5] - 0x2954u, 0u);                                  /* 0x019DBC */
    push_long(m, r, 0x019DC6u);                                      /* 0x019DC0 jsr $12b24.l */
    if (Gl_012B24(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2954u, rd32(m, r->a[7]));                    /* 0x019DC6 */
    r->a[7] += 4u;
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x019DCA */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x019DCE */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u));                     /* 0x019DD0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] / (int32_t)0x1C0u);        /* 0x019DD2 */
    r->d[1] = rd32(m, r->a[4] + 0x44u);                              /* 0x019DDA */
    r->d[1] += r->d[0];                                              /* 0x019DDE */
    wr32(m, r->a[4] + 0x44u, r->d[1]);                               /* 0x019DE0 */
    wr32(m, r->a[4] + 0x38u, rd32(m, r->a[4] + 0x38u) + r->d[1]);    /* 0x019DE4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[4] + 0x38u))); /* 0x019DE8 */
    wr16(m, r->a[4] + 0x34u, r->d[0]);                               /* 0x019DEC */
    wr16(m, r->a[4] + 0x18u, r->d[0]);                               /* 0x019DF0 */
    wr16(m, r->a[5] - 0x7F48u, rd16(m, r->a[5] - 0x7F48u) + 8u);     /* 0x019DF4 */
    push_long(m, r, 0x019E00u);                                      /* 0x019DFA jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x019E00 */
    return 0;
}

/* ROM 0x019E0C: Scroll layer handler. */
static int sub_019E0C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[5] - 0x2950u);                            /* 0x019E0C */
    wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) - r->d[0]);    /* 0x019E10 */
    if ((int32_t)rd32(m, r->a[4] + 0x10u) > (int32_t)0xFFFF2000u)    /* 0x019E14..0x019E1C */
        goto L_019E26;
    wr32(m, r->a[4] + 0x10u, 0xFFFF2000u);                           /* 0x019E1E */

L_019E26:
    return sub_019DB8(m, r);                                         /* 0x019E26 */
}

/* DATA 0x019E28-0x019E6D: layer strip sequence looping at 019E40. */

/* ROM 0x019E6E: Schedule a single event after 390 frames. */
static int sub_019E6E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x019E78u: goto L_019E78;
    default: break;
    }

    push_word(m, r, 0x186u);                                         /* 0x019E6E */
    push_long(m, r, 0x019E78u);                                      /* 0x019E72 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019E78:
    r->a[7] += 2u;                                                   /* 0x019E78 */
    r->d[3] = 6u;                                                    /* 0x019E7A */
    r->d[4] = 0u;                                                    /* 0x019E7C */
    r->d[0] = 0xFFFED000u;                                           /* 0x019E7E */
    r->d[2] = 0x18000u;                                              /* 0x019E84 */
    push_long(m, r, 0x019E90u);                                      /* 0x019E8A jsr $3a590.l */
    if (Gl_03A590(m, r) < 0)
        return -1;
    push_long(m, r, 0x019E96u);                                      /* 0x019E90 jsr $16d0.l */
    return finish_task(m, r);
}

/* ROM 0x019E96: Trigger events at the scroll thresholds in the table. */
static int sub_019E96(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x019EBCu: goto L_019EBC;
    default: break;
    }

    r->d[3] = 6u;                                                    /* 0x019E96 */
    r->d[4] = 0u;                                                    /* 0x019E98 */
    r->a[3] = 0x19ED2u;                                              /* 0x019E9A */

L_019E9E:
    r->d[7] = set_word(r->d[7], rd16(m, r->a[3]));                   /* 0x019E9E */
    r->a[3] += 2u;
    if ((int16_t)r->d[7] < 0)                                        /* 0x019EA0 */
        goto L_019ECC;
    r->d[7] = (uint32_t)(int32_t)(int16_t)r->d[7];                   /* 0x019EA2 */
    r->d[7] <<= 8u;                                                  /* 0x019EA4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));                   /* 0x019EA6 */
    r->a[3] += 2u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                   /* 0x019EA8 */
    r->d[0] <<= 8u;                                                  /* 0x019EAA */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[3]));                   /* 0x019EAC */
    r->a[3] += 2u;
    r->d[2] = (uint32_t)(int32_t)(int16_t)r->d[2];                   /* 0x019EAE */
    r->d[2] <<= 8u;                                                  /* 0x019EB0 */

L_019EB2:
    push_word(m, r, 1u);                                             /* 0x019EB2 */
    push_long(m, r, 0x019EBCu);                                      /* 0x019EB6 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019EBC:
    r->a[7] += 2u;                                                   /* 0x019EBC */
    /* 0x019EBE cmp.l -$2964(a5), d7 */
    if ((int32_t)r->d[7] > (int32_t)rd32(m, r->a[5] - 0x2964u))      /* 0x019EC2 */
        goto L_019EB2;
    push_long(m, r, 0x019ECAu);                                      /* 0x019EC4 jsr $3a590.l */
    if (Gl_03A590(m, r) < 0)
        return -1;
    goto L_019E9E;                                                   /* 0x019ECA */

L_019ECC:
    push_long(m, r, 0x019ED2u);                                      /* 0x019ECC jsr $16d0.l */
    return finish_task(m, r);
}

/* DATA 0x019ED2-0x019EEB: four triples of scroll threshold and coordinates, then FFFF. */

/* ROM 0x019EEC: Schedule event 19 after 72 frames. */
static int sub_019EEC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x019EF6u: goto L_019EF6;
    default: break;
    }

    push_word(m, r, 0x48u);                                          /* 0x019EEC */
    push_long(m, r, 0x019EF6u);                                      /* 0x019EF0 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019EF6:
    r->a[7] += 2u;                                                   /* 0x019EF6 */
    r->d[3] = 0x13u;                                                 /* 0x019EF8 */
    r->d[4] = 0u;                                                    /* 0x019EFA */
    push_long(m, r, 0x019F02u);                                      /* 0x019EFC jsr $3a42e.l */
    if (Gl_03A42E(m, r) < 0)
        return -1;
    push_long(m, r, 0x019F08u);                                      /* 0x019F02 jsr $16d0.l */
    return finish_task(m, r);
}

/* ROM 0x019F08: Cycle a five-color palette until scrolling stops. */
static int sub_019F08(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x019F16u: goto L_019F16;
    case 0x019F2Eu: goto L_019F2E;
    default: break;
    }

    r->a[3] = 0x19F4Cu;                                              /* 0x019F08 */

L_019F0C:
    push_word(m, r, 3u);                                             /* 0x019F0C */
    push_long(m, r, 0x019F16u);                                      /* 0x019F10 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019F16:
    r->a[7] += 2u;                                                   /* 0x019F16 */
    r->d[1] = 4u;                                                    /* 0x019F18 */
    r->d[0] = set_word(r->d[0], 0x496Cu);                            /* 0x019F1A */
    r->a[0] = r->a[3];                                               /* 0x019F1E */
    push_long(m, r, 0x019F24u);                                      /* 0x019F20 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x019F24 */
    push_long(m, r, 0x019F2Eu);                                      /* 0x019F28 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_019F2E:
    r->a[7] += 2u;                                                   /* 0x019F2E */
    r->a[3] = r->a[3] + 0xAu;                                        /* 0x019F30 */
    /* 0x019F34 cmpa.l #$19fec, a3 */
    if ((uint32_t)r->a[3] < 0x19FECu)                                /* 0x019F3A */
        goto L_019F40;
    r->a[3] = 0x19F4Cu;                                              /* 0x019F3C */

L_019F40:
    /* 0x019F40 tst.l -$2964(a5) */
    if ((uint32_t)rd32(m, r->a[5] - 0x2964u) != 0)                   /* 0x019F44 */
        goto L_019F0C;
    push_long(m, r, 0x019F4Cu);                                      /* 0x019F46 jsr $16d0.l */
    return finish_task(m, r);
}

/* DATA 0x019F4C-0x019FEB: sixteen five-color frames indexed by A3 at 019F1E. */

/* DATA 0x019FEC-0x01A257: ten 31-word palettes referenced by stage 4 tasks. */

/* ROM 0x01A3B6: Accelerate one axis and slow the other during the stage change. */
static int sub_01A3B6(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[5] - 0x2950u);                            /* 0x01A3B6 */
    r->d[0] += 2u;                                                   /* 0x01A3BA */
    /* 0x01A3BC cmpi.l #$200, d0 */
    if ((int32_t)r->d[0] <= 0x200)                                   /* 0x01A3C2 */
        goto L_01A3CA;
    r->d[0] = 0x200u;                                                /* 0x01A3C4 */

L_01A3CA:
    wr32(m, r->a[5] - 0x2950u, r->d[0]);                             /* 0x01A3CA */
    r->d[6] -= r->d[0];                                              /* 0x01A3CE */
    r->d[1] = 0xE0u;                                                 /* 0x01A3D0 */
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x01A3D6 */
    r->d[0] -= 6u;                                                   /* 0x01A3DA */
    /* 0x01A3DC cmp.l d1, d0 */
    if ((int32_t)r->d[0] >= (int32_t)r->d[1])                        /* 0x01A3DE */
        goto L_01A3E2;
    r->d[0] = r->d[1];                                               /* 0x01A3E0 */

L_01A3E2:
    wr32(m, r->a[5] - 0x2954u, r->d[0]);                             /* 0x01A3E2 */
    push_long(m, r, r->d[7]);                                        /* 0x01A3E6 movem.l d6-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x01A3F0u);                                      /* 0x01A3EA jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x2964u, 0u);                                  /* 0x01A3F0 */
    push_long(m, r, 0x01A3F8u);                                      /* 0x01A3F4 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A3FEu);                                      /* 0x01A3F8 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A404u);                                      /* 0x01A3FE jsr $1320e.l */
    if (update_layers(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x01A404 movem.l (a7)+, d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                                   /* 0x01A408 */
    return 0;
}

/* ROM 0x01A40A: Clear three tilemaps and load the stage palettes. */
static int sub_01A40A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x01A416u: goto L_01A416;
    case 0x01A424u: goto L_01A424;
    case 0x01A440u: goto L_01A440;
    case 0x01A44Cu: goto L_01A44C;
    case 0x01A462u: goto L_01A462;
    case 0x01A49Au: goto L_01A49A;
    case 0x01A4B2u: goto L_01A4B2;
    case 0x01A4CAu: goto L_01A4CA;
    case 0x01A4E2u: goto L_01A4E2;
    case 0x01A4F6u: goto L_01A4F6;
    case 0x01A50Eu: goto L_01A50E;
    case 0x01A522u: goto L_01A522;
    case 0x01A53Au: goto L_01A53A;
    case 0x01A552u: goto L_01A552;
    case 0x01A56Cu: goto L_01A56C;
    case 0x01A580u: goto L_01A580;
    default: break;
    }

    r->a[0] = 0x616000u;                                             /* 0x01A40A */
    push_long(m, r, 0x01A416u);                                      /* 0x01A410 jsr $13414.l */
    return clear_strip(m, r, 0);

L_01A416:
    r->a[3] = 0x616000u;                                             /* 0x01A416 */
    r->a[2] = 0x1A590u;                                              /* 0x01A41C */
    push_long(m, r, 0x01A424u);                                      /* 0x01A420 jsr $13090(pc) */
    rc = load_strips(m, r, 0);
    if (rc <= 0)
        return rc;

L_01A424:
    r->d[1] = 0x1Eu;                                                 /* 0x01A424 */
    r->d[0] = set_word(r->d[0], 0x2004u);                            /* 0x01A426 */
    r->a[0] = 0x136CEu;                                              /* 0x01A42A */
    push_long(m, r, 0x01A434u);                                      /* 0x01A430 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    r->a[0] = 0x610000u;                                             /* 0x01A434 */
    push_long(m, r, 0x01A440u);                                      /* 0x01A43A jsr $13414.l */
    return clear_strip(m, r, 0);

L_01A440:
    r->a[0] = 0x612000u;                                             /* 0x01A440 */
    push_long(m, r, 0x01A44Cu);                                      /* 0x01A446 jsr $13414.l */
    return clear_strip(m, r, 0);

L_01A44C:
    push_long(m, r, 0x01A452u);                                      /* 0x01A44C jsr $13000.l */
    if (Gl_013000(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A458u);                                      /* 0x01A452 jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A458 */
    push_long(m, r, 0x01A462u);                                      /* 0x01A45C jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A462:
    r->a[7] += 2u;                                                   /* 0x01A462 */
    wr16(m, r->a[5] - 0x7F18u, 0x7008u);                             /* 0x01A464 */
    wr16(m, r->a[5] - 0x7F1Cu, 0x7005u);                             /* 0x01A46A */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7002u);                             /* 0x01A470 */
    r->d[1] = 0x1Eu;                                                 /* 0x01A476 */
    r->d[2] = set_word(r->d[2], 0x2Au);                              /* 0x01A478 */
    r->d[0] = set_word(r->d[0], 0x2004u);                            /* 0x01A47C */
    r->a[0] = 0x19FECu;                                              /* 0x01A480 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x80u);                    /* 0x01A484 */
    r->a[0] = 0x1A02Au;                                              /* 0x01A488 */
    push_long(m, r, 0x01A490u);                                      /* 0x01A48C jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A490 */
    push_long(m, r, 0x01A49Au);                                      /* 0x01A494 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A49A:
    r->a[7] += 2u;                                                   /* 0x01A49A */
    r->d[0] = set_word(r->d[0], 0x2104u);                            /* 0x01A49C */
    r->a[0] = 0x1A068u;                                              /* 0x01A4A0 */
    push_long(m, r, 0x01A4A8u);                                      /* 0x01A4A4 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A4A8 */
    push_long(m, r, 0x01A4B2u);                                      /* 0x01A4AC jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A4B2:
    r->a[7] += 2u;                                                   /* 0x01A4B2 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x80u);                    /* 0x01A4B4 */
    r->a[0] = 0x1A0A6u;                                              /* 0x01A4B8 */
    push_long(m, r, 0x01A4C0u);                                      /* 0x01A4BC jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A4C0 */
    push_long(m, r, 0x01A4CAu);                                      /* 0x01A4C4 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A4CA:
    r->a[7] += 2u;                                                   /* 0x01A4CA */
    r->d[0] = set_word(r->d[0], 0x2204u);                            /* 0x01A4CC */
    r->a[0] = 0x1A0E4u;                                              /* 0x01A4D0 */
    push_long(m, r, 0x01A4D8u);                                      /* 0x01A4D4 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A4D8 */
    push_long(m, r, 0x01A4E2u);                                      /* 0x01A4DC jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A4E2:
    r->a[7] += 2u;                                                   /* 0x01A4E2 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x80u);                    /* 0x01A4E4 */
    push_long(m, r, 0x01A4ECu);                                      /* 0x01A4E8 jsr $2d74.w */
    if (Gl_002D74(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A4EC */
    push_long(m, r, 0x01A4F6u);                                      /* 0x01A4F0 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A4F6:
    r->a[7] += 2u;                                                   /* 0x01A4F6 */
    r->d[0] = set_word(r->d[0], 0x2304u);                            /* 0x01A4F8 */
    r->a[0] = 0x1A122u;                                              /* 0x01A4FC */
    push_long(m, r, 0x01A504u);                                      /* 0x01A500 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A504 */
    push_long(m, r, 0x01A50Eu);                                      /* 0x01A508 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A50E:
    r->a[7] += 2u;                                                   /* 0x01A50E */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x80u);                    /* 0x01A510 */
    push_long(m, r, 0x01A518u);                                      /* 0x01A514 jsr $2d74.w */
    if (Gl_002D74(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A518 */
    push_long(m, r, 0x01A522u);                                      /* 0x01A51C jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A522:
    r->a[7] += 2u;                                                   /* 0x01A522 */
    r->d[0] = set_word(r->d[0], 0x2404u);                            /* 0x01A524 */
    r->a[0] = 0x1A160u;                                              /* 0x01A528 */
    push_long(m, r, 0x01A530u);                                      /* 0x01A52C jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A530 */
    push_long(m, r, 0x01A53Au);                                      /* 0x01A534 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A53A:
    r->a[7] += 2u;                                                   /* 0x01A53A */
    r->d[0] = set_word(r->d[0], 0x2484u);                            /* 0x01A53C */
    r->a[0] = 0x1A19Eu;                                              /* 0x01A540 */
    push_long(m, r, 0x01A548u);                                      /* 0x01A544 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A548 */
    push_long(m, r, 0x01A552u);                                      /* 0x01A54C jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A552:
    r->a[7] += 2u;                                                   /* 0x01A552 */
    r->d[0] = set_word(r->d[0], 0x2504u);                            /* 0x01A554 */
    r->a[0] = 0x136CEu;                                              /* 0x01A558 */
    push_long(m, r, 0x01A562u);                                      /* 0x01A55E jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A562 */
    push_long(m, r, 0x01A56Cu);                                      /* 0x01A566 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A56C:
    r->a[7] += 2u;                                                   /* 0x01A56C */
    r->d[0] = set_word(r->d[0], 0x2584u);                            /* 0x01A56E */
    push_long(m, r, 0x01A576u);                                      /* 0x01A572 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A576 */
    push_long(m, r, 0x01A580u);                                      /* 0x01A57A jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A580:
    r->a[7] += 2u;                                                   /* 0x01A580 */
    r->d[0] = set_word(r->d[0], 0x2604u);                            /* 0x01A582 */
    push_long(m, r, 0x01A58Au);                                      /* 0x01A586 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_long(m, r, 0x01A590u);                                      /* 0x01A58A jsr $16d0.l */
    return finish_task(m, r);
}

/* DATA 0x01A590-0x01A5B9: tilemap commands loaded at 01A41C. */

/* ROM 0x01A5BA: Blend the palettes and restart two layers. */
static int sub_01A5BA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x01A5E2u: goto L_01A5E2;
    case 0x01A5FCu: goto L_01A5FC;
    case 0x01A60Au: goto L_01A60A;
    case 0x01A61Au: goto L_01A61A;
    default: break;
    }

    r->d[1] = 0x1Eu;                                                 /* 0x01A5BA */
    r->d[7] = set_word(r->d[7], 0x7Fu);                              /* 0x01A5BC */

L_01A5C0:
    r->d[0] = set_word(r->d[0], 0x2004u);                            /* 0x01A5C0 */
    r->a[0] = 0x19FECu;                                              /* 0x01A5C4 */
    r->d[2] = 2u;                                                    /* 0x01A5C8 */
    push_long(m, r, 0x01A5CEu);                                      /* 0x01A5CA jsr $2cca.w */
    if (Gl_002CCA(m, r) < 0)
        return -1;
    r->d[2] = 2u;                                                    /* 0x01A5CE */
    r->d[0] = set_word(r->d[0], 0x2984u);                            /* 0x01A5D0 */
    push_long(m, r, 0x01A5D8u);                                      /* 0x01A5D4 jsr $2d44.w */
    if (Gl_002D44(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A5D8 */
    push_long(m, r, 0x01A5E2u);                                      /* 0x01A5DC jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A5E2:
    r->a[7] += 2u;                                                   /* 0x01A5E2 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                       /* 0x01A5E4 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_01A5C0;
    wr16(m, r->a[5] - 0x7F1Au, 0x500Bu);                             /* 0x01A5E8 */
    wr32(m, r->a[5] - 0x4324u, 0u);                                  /* 0x01A5EE */
    push_word(m, r, 1u);                                             /* 0x01A5F2 */
    push_long(m, r, 0x01A5FCu);                                      /* 0x01A5F6 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A5FC:
    r->a[7] += 2u;                                                   /* 0x01A5FC */
    r->a[0] = 0x614000u;                                             /* 0x01A5FE */
    push_long(m, r, 0x01A60Au);                                      /* 0x01A604 jsr $13414.l */
    return clear_strip(m, r, 0);

L_01A60A:
    push_long(m, r, 0x01A610u);                                      /* 0x01A60A jsr $13048.l */
    if (Gl_013048(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01A610 */
    push_long(m, r, 0x01A61Au);                                      /* 0x01A614 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01A61A:
    r->a[7] += 2u;                                                   /* 0x01A61A */
    wr32(m, r->a[5] - 0x2950u, 0u);                                  /* 0x01A61C */
    wr8(m, r->a[5] - 0x44F4u, 0xFFu);                                /* 0x01A620 */
    wr32(m, r->a[5] - 0x4514u, 0x14000u);                            /* 0x01A624 */
    wr16(m, r->a[5] - 0x44FCu, 0x240u);                              /* 0x01A62C */
    wr8(m, r->a[5] - 0x42F4u, 0xFFu);                                /* 0x01A632 */
    wr32(m, r->a[5] - 0x4314u, 0x8000u);                             /* 0x01A636 */
    wr16(m, r->a[5] - 0x42FCu, 0x180u);                              /* 0x01A63E */
    push_long(m, r, 0x01A64Au);                                      /* 0x01A644 jsr $16d0.l */
    return finish_task(m, r);
}

/* ROM 0x01ABDA: Animate two palette banks until the scroll threshold. */
static int sub_01ABDA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x01ABE8u: goto L_01ABE8;
    case 0x01AC00u: goto L_01AC00;
    default: break;
    }

    r->a[3] = 0x1AC2Eu;                                              /* 0x01ABDA */

L_01ABDE:
    push_word(m, r, 2u);                                             /* 0x01ABDE */
    push_long(m, r, 0x01ABE8u);                                      /* 0x01ABE2 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01ABE8:
    r->a[7] += 2u;                                                   /* 0x01ABE8 */
    r->d[1] = 4u;                                                    /* 0x01ABEA */
    r->d[0] = set_word(r->d[0], 0x47ECu);                            /* 0x01ABEC */
    r->a[0] = r->a[3];                                               /* 0x01ABF0 */
    push_long(m, r, 0x01ABF6u);                                      /* 0x01ABF2 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_word(m, r, 2u);                                             /* 0x01ABF6 */
    push_long(m, r, 0x01AC00u);                                      /* 0x01ABFA jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01AC00:
    r->a[7] += 2u;                                                   /* 0x01AC00 */
    r->d[1] = 4u;                                                    /* 0x01AC02 */
    r->d[0] = set_word(r->d[0], 0x67ECu);                            /* 0x01AC04 */
    r->a[0] = r->a[3];                                               /* 0x01AC08 */
    push_long(m, r, 0x01AC0Eu);                                      /* 0x01AC0A jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    r->a[3] = r->a[3] + 0xAu;                                        /* 0x01AC0E */
    /* 0x01AC12 cmpa.l #$1acce, a3 */
    if ((uint32_t)r->a[3] < 0x1ACCEu)                                /* 0x01AC18 */
        goto L_01AC1E;
    r->a[3] = 0x1AC2Eu;                                              /* 0x01AC1A */

L_01AC1E:
    /* 0x01AC1E cmpi.l #$1b8000, -$2964(a5) */
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < 0x1B8000)              /* 0x01AC26 */
        goto L_01ABDE;
    push_long(m, r, 0x01AC2Eu);                                      /* 0x01AC28 jsr $16d0.l */
    return finish_task(m, r);
}

/* DATA 0x01AC2E-0x01ACCD: sixteen five-color frames shared by the two palette banks. */

/* ROM 0x01ACCE: Fade the three layers and signal the stage transition. */
static int sub_01ACCE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x01ACDEu: goto L_01ACDE;
    case 0x01AD48u: goto L_01AD48;
    case 0x01AD78u: goto L_01AD78;
    case 0x01ADA4u: goto L_01ADA4;
    case 0x01ADC8u: goto L_01ADC8;
    case 0x01ADECu: goto L_01ADEC;
    default: break;
    }

    push_long(m, r, 0x01ACD4u);                                      /* 0x01ACCE jsr $5948.l */
    if (sub_005948(m, r) < 0)
        return -1;
    push_word(m, r, 3u);                                             /* 0x01ACD4 */
    push_long(m, r, 0x01ACDEu);                                      /* 0x01ACD8 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01ACDE:
    r->a[7] += 2u;                                                   /* 0x01ACDE */
    wr16(m, r->a[5] - 0x7F18u, 0x7002u);                             /* 0x01ACE0 */
    wr16(m, r->a[5] - 0x7F1Au, 0x7008u);                             /* 0x01ACE6 */
    wr16(m, r->a[5] - 0x7F1Cu, 0x7006u);                             /* 0x01ACEC */
    wr16(m, r->a[5] - 0x7F1Eu, 0x7004u);                             /* 0x01ACF2 */
    wr16(m, r->a[5] - 0x7F20u, 0xD3DDu);                             /* 0x01ACF8 */
    r->d[1] = 0x1Eu;                                                 /* 0x01ACFE */
    r->a[0] = 0x136CEu;                                              /* 0x01AD00 */
    r->d[0] = set_word(r->d[0], 0x2504u);                            /* 0x01AD06 */
    push_long(m, r, 0x01AD0Eu);                                      /* 0x01AD0A jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], 0x2584u);                            /* 0x01AD0E */
    push_long(m, r, 0x01AD16u);                                      /* 0x01AD12 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], 0x2604u);                            /* 0x01AD16 */
    push_long(m, r, 0x01AD1Eu);                                      /* 0x01AD1A jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    r->a[0] = 0x1370Cu;                                              /* 0x01AD1E */
    r->d[0] = set_word(r->d[0], 0x2684u);                            /* 0x01AD24 */
    push_long(m, r, 0x01AD2Cu);                                      /* 0x01AD28 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_long(m, r, 0x01AD32u);                                      /* 0x01AD2C jsr $13474.l */
    if (Gl_013474(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F22u, rd16(m, r->a[5] - 0x7F22u) | 0xF000u); /* 0x01AD32 */
    wr16(m, r->a[5] - 0x7F2Au, 0xF000u);                             /* 0x01AD38 */
    push_word(m, r, 2u);                                             /* 0x01AD3E */
    push_long(m, r, 0x01AD48u);                                      /* 0x01AD42 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01AD48:
    r->a[7] += 2u;                                                   /* 0x01AD48 */
    r->d[5] = set_word(r->d[5], 0xF000u);                            /* 0x01AD4A */
    r->d[7] = set_word(r->d[7], 0xFCu);                              /* 0x01AD4E */
    r->d[1] = 0x1Eu;                                                 /* 0x01AD52 */

L_01AD54:
    /* 0x01AD54 tst.w d5 */
    if ((uint16_t)r->d[5] == 0)                                      /* 0x01AD56 */
        goto L_01AD60;
    r->d[5] = set_word(r->d[5], r->d[5] - 0x1000u);                  /* 0x01AD58 */
    wr16(m, r->a[5] - 0x7F2Au, r->d[5]);                             /* 0x01AD5C */

L_01AD60:
    r->d[2] = 4u;                                                    /* 0x01AD60 */
    r->d[0] = set_word(r->d[0], 0x2684u);                            /* 0x01AD62 */
    r->a[0] = 0x1A21Au;                                              /* 0x01AD66 */
    push_long(m, r, 0x01AD6Eu);                                      /* 0x01AD6A jsr $2cca.w */
    if (Gl_002CCA(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01AD6E */
    push_long(m, r, 0x01AD78u);                                      /* 0x01AD72 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01AD78:
    r->a[7] += 2u;                                                   /* 0x01AD78 */
    r->d[6] = set_word(r->d[6], r->d[7]);                            /* 0x01AD7A */
    r->d[6] = set_word(r->d[6], r->d[6] - 0xC0u);                    /* 0x01AD7C */
    r->d[6] = set_word(r->d[6], r->d[6] + r->d[6]);                  /* 0x01AD80 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] - 0x4713u));         /* 0x01AD82 */
    r->d[2] = set_word(r->d[2], (int16_t)r->d[2] >> 2u);             /* 0x01AD86 */
    /* 0x01AD88 cmp.w d6, d2 */
    if ((int16_t)r->d[2] >= (int16_t)r->d[6])                        /* 0x01AD8A */
        goto L_01AD8E;
    r->d[2] = set_word(r->d[2], r->d[6]);                            /* 0x01AD8C */

L_01AD8E:
    r->d[0] = set_word(r->d[0], 0x2504u);                            /* 0x01AD8E */
    r->a[0] = 0x1A1DCu;                                              /* 0x01AD92 */
    push_long(m, r, 0x01AD9Au);                                      /* 0x01AD96 jsr $2d74.w */
    if (Gl_002D74(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01AD9A */
    push_long(m, r, 0x01ADA4u);                                      /* 0x01AD9E jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01ADA4:
    r->a[7] += 2u;                                                   /* 0x01ADA4 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] - 0x4513u));         /* 0x01ADA6 */
    r->d[2] = set_word(r->d[2], (int16_t)r->d[2] >> 2u);             /* 0x01ADAA */
    /* 0x01ADAC cmp.w d6, d2 */
    if ((int16_t)r->d[2] >= (int16_t)r->d[6])                        /* 0x01ADAE */
        goto L_01ADB2;
    r->d[2] = set_word(r->d[2], r->d[6]);                            /* 0x01ADB0 */

L_01ADB2:
    r->d[0] = set_word(r->d[0], 0x2584u);                            /* 0x01ADB2 */
    r->a[0] = 0x1A1DCu;                                              /* 0x01ADB6 */
    push_long(m, r, 0x01ADBEu);                                      /* 0x01ADBA jsr $2d74.w */
    if (Gl_002D74(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01ADBE */
    push_long(m, r, 0x01ADC8u);                                      /* 0x01ADC2 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01ADC8:
    r->a[7] += 2u;                                                   /* 0x01ADC8 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] - 0x4313u));         /* 0x01ADCA */
    r->d[2] = set_word(r->d[2], (int16_t)r->d[2] >> 2u);             /* 0x01ADCE */
    /* 0x01ADD0 cmp.w d6, d2 */
    if ((int16_t)r->d[2] >= (int16_t)r->d[6])                        /* 0x01ADD2 */
        goto L_01ADD6;
    r->d[2] = set_word(r->d[2], r->d[6]);                            /* 0x01ADD4 */

L_01ADD6:
    r->d[0] = set_word(r->d[0], 0x2604u);                            /* 0x01ADD6 */
    r->a[0] = 0x1A1DCu;                                              /* 0x01ADDA */
    push_long(m, r, 0x01ADE2u);                                      /* 0x01ADDE jsr $2d74.w */
    if (Gl_002D74(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                             /* 0x01ADE2 */
    push_long(m, r, 0x01ADECu);                                      /* 0x01ADE6 jsr $14f2.l */
    return Gl_0014F2(m, r);

L_01ADEC:
    r->a[7] += 2u;                                                   /* 0x01ADEC */
    /* 0x01ADEE tst.w d7 */
    if ((uint16_t)r->d[7] == 0)                                      /* 0x01ADF0 */
        goto L_01AE08;
    r->d[0] = 4u;                                                    /* 0x01ADF2 */
    /* 0x01ADF4 cmpi.w #$80, d7 */
    if ((uint16_t)r->d[7] < 0x80u)                                   /* 0x01ADF8 */
        goto L_01ADFC;
    r->d[0] = 8u;                                                    /* 0x01ADFA */

L_01ADFC:
    r->d[7] = set_word(r->d[7], r->d[7] - r->d[0]);                  /* 0x01ADFC */
    if ((int16_t)r->d[7] >= 0)                                       /* 0x01ADFE */
        goto L_01AD54;
    r->d[7] = 0u;                                                    /* 0x01AE02 */
    goto L_01AD54;                                                   /* 0x01AE04 */

L_01AE08:
    wr16(m, r->a[5] - 0x5CE4u, 0xFFFFu);                             /* 0x01AE08 */
    push_long(m, r, 0x01AE14u);                                      /* 0x01AE0E jsr $16d0.l */
    return finish_task(m, r);
}

/* ROM 0x01B41C: Scroll layer handler. */
static int sub_01B41C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01B422u);                                      /* 0x01B41C jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x103u);                                /* 0x01B422 */
    r->d[0] = 0x20000u;                                              /* 0x01B428 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xAAABu));                /* 0x01B42E */
    r->a[0] = 0x1B82Eu;                                              /* 0x01B432 */
    push_long(m, r, 0x01B43Cu);                                      /* 0x01B436 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x01B43C */
    wr32(m, r->a[4], 0x1B446u);                                      /* 0x01B440 */
    return sub_01B446(m, r);
}

/* ROM 0x01B446: Scroll layer handler. */
static int sub_01B446(const f3mem_t *m, f3regs_t *r)
{
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) >= (int32_t)0x1BDA00u)   /* 0x01B446..0x01B44E */
        goto L_01B466;
    push_long(m, r, 0x01B456u);                                      /* 0x01B450 jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F40u, rd16(m, r->a[5] - 0x7F40u) + 8u);     /* 0x01B456 */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) + 8u);         /* 0x01B45A */
    push_long(m, r, 0x01B464u);                                      /* 0x01B45E jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x01B464 */
    return 0;

L_01B466:
    push_word(m, r, 0x46u);                                          /* 0x01B466 */
    push_long(m, r, 0x01B470u);                                      /* 0x01B46A jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                   /* 0x01B470 */
    push_long(m, r, 0x1B4D2u);                                       /* 0x01B472 */
    push_word(m, r, 1u);                                             /* 0x01B478 */
    push_long(m, r, 0x01B482u);                                      /* 0x01B47C jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01B482 */
    wr32(m, r->a[4], 0x1B48Au);                                      /* 0x01B484 */
    return sub_01B48A(m, r);
}

/* ROM 0x01B48A: Scroll layer handler. */
static int sub_01B48A(const f3mem_t *m, f3regs_t *r)
{
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) >= (int32_t)0x1C2200u)   /* 0x01B48A..0x01B492 */
        goto L_01B5BE;
    push_long(m, r, 0x01B49Cu);                                      /* 0x01B496 jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F40u, rd16(m, r->a[5] - 0x7F40u) + 8u);     /* 0x01B49C */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) + 8u);         /* 0x01B4A0 */
    wr16(m, r->a[4] + 0x18u, rd16(m, r->a[4] + 0x18u) + 0x20u);      /* 0x01B4A4 */
    push_long(m, r, 0x01B4B0u);                                      /* 0x01B4AA jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x01B4B0 */
    return 0;

L_01B5BE:
    r->d[0] = 0u;                                                    /* 0x01B5BE */
    r->a[0] = rd32(m, r->a[5] - 0x5CC0u);                            /* 0x01B5C0 */
    push_long(m, r, 0x01B5CAu);                                      /* 0x01B5C4 jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;
    push_long(m, r, 0x01B5D0u);                                      /* 0x01B5CA jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F40u, rd16(m, r->a[5] - 0x7F40u) + 8u);     /* 0x01B5D0 */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) + 8u);         /* 0x01B5D4 */
    wr16(m, r->a[4] + 0x18u, rd16(m, r->a[4] + 0x18u) + 0x20u);      /* 0x01B5D8 */
    push_long(m, r, 0x01B5E4u);                                      /* 0x01B5DE jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x1B5ECu);                                      /* 0x01B5E4 */
    r->a[7] += 4u;                                                   /* 0x01B5EA */
    return 0;
}

/* ROM 0x01B5EC: Scroll layer handler. */
static int sub_01B5EC(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                                    /* 0x01B5EC */
    r->a[0] = rd32(m, r->a[5] - 0x5CC0u);                            /* 0x01B5EE */
    r->a[0] = r->a[0] + 0x800u;                                      /* 0x01B5F2 */
    push_long(m, r, 0x01B5FCu);                                      /* 0x01B5F6 jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;
    push_long(m, r, 0x01B602u);                                      /* 0x01B5FC jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F40u, rd16(m, r->a[5] - 0x7F40u) + 8u);     /* 0x01B602 */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) + 8u);         /* 0x01B606 */
    wr16(m, r->a[4] + 0x18u, rd16(m, r->a[4] + 0x18u) + 0x20u);      /* 0x01B60A */
    push_long(m, r, 0x01B616u);                                      /* 0x01B610 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x1B61Eu);                                      /* 0x01B616 */
    r->a[7] += 4u;                                                   /* 0x01B61C */
    return 0;
}

/* ROM 0x01B61E: Scroll layer handler. */
static int sub_01B61E(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] - 0x5CCCu, 0x87u);                                /* 0x01B61E */
    push_long(m, r, 0x01B62Au);                                      /* 0x01B624 jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F40u, rd16(m, r->a[5] - 0x7F40u) + 8u);     /* 0x01B62A */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) + 8u);         /* 0x01B62E */
    wr16(m, r->a[4] + 0x18u, rd16(m, r->a[4] + 0x18u) + 0x20u);      /* 0x01B632 */
    push_long(m, r, 0x01B63Eu);                                      /* 0x01B638 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x1B646u);                                      /* 0x01B63E */
    r->a[7] += 4u;                                                   /* 0x01B644 */
    return 0;
}

/* ROM 0x01B646: Scroll layer handler. */
static int sub_01B646(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x44u, 0x20000u);                              /* 0x01B646 */
    wr16(m, r->a[4] + 0x4Cu, 0x42u);                                 /* 0x01B64E */
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x01B654 */
    wr32(m, r->a[4] + 0x48u, 0u);                                    /* 0x01B658 */
    wr32(m, r->a[4], 0x1B662u);                                      /* 0x01B65C */
    return sub_01B662(m, r);
}

/* ROM 0x01B662: Scroll layer handler. */
static int sub_01B662(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[4] + 0x4Cu) < 0)                       /* 0x01B662..0x01B666 */
        goto L_01B66C;
    wr16(m, r->a[4] + 0x4Cu, rd16(m, r->a[4] + 0x4Cu) - 1u);         /* 0x01B668 */

L_01B66C:
    r->d[0] = rd32(m, r->a[4] + 0x44u);                              /* 0x01B66C */
    r->d[0] -= rd32(m, r->a[5] - 0x2960u);                           /* 0x01B670 */
    wr32(m, r->a[4] + 0x10u, r->d[0]);                               /* 0x01B674 */
    if ((int32_t)r->d[0] <= (int32_t)0xFFFF8000u)                    /* 0x01B678..0x01B67E */
        goto L_01B826;
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8u);                    /* 0x01B682 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x100u));       /* 0x01B684 */
    wr16(m, r->a[4] + 0x28u, r->d[0]);                               /* 0x01B688 */
    if (rd32(m, r->a[4] + 0x40u) >= 0x3C00u)                         /* 0x01B68C..0x01B694 */
        goto L_01B6B4;
    r->d[0] = rd32(m, r->a[4] + 0x48u);                              /* 0x01B696 */
    r->d[0] += 3u;                                                   /* 0x01B69A */
    if ((int32_t)r->d[0] <= (int32_t)0xC0u)                          /* 0x01B69C..0x01B6A2 */
        goto L_01B6AA;
    r->d[0] = 0xC0u;                                                 /* 0x01B6A4 */

L_01B6AA:
    wr32(m, r->a[4] + 0x48u, r->d[0]);                               /* 0x01B6AA */
    wr32(m, r->a[4] + 0x40u, rd32(m, r->a[4] + 0x40u) + r->d[0]);    /* 0x01B6AE */
    goto L_01B6C4;                                                   /* 0x01B6B2 */

L_01B6B4:
    r->d[0] = 0x5C00u;                                               /* 0x01B6B4 */
    r->d[0] -= rd32(m, r->a[4] + 0x40u);                             /* 0x01B6BA */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6u);                    /* 0x01B6BE */
    wr32(m, r->a[4] + 0x40u, rd32(m, r->a[4] + 0x40u) + r->d[0]);    /* 0x01B6C0 */

L_01B6C4:
    if (rd32(m, r->a[4] + 0x40u) < 0x4C00u)                          /* 0x01B6C4..0x01B6CC */
        goto L_01B6D6;
    wr32(m, r->a[4] + 0x40u, 0x4C00u);                               /* 0x01B6CE */

L_01B6D6:
    push_long(m, r, 0x01B6DCu);                                      /* 0x01B6D6 jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    wr32(m, r->a[5] - 0x7F40u, 0u);                                  /* 0x01B6DC */
    wr8(m, r->a[5] - 0x7F31u, 0x80u);                                /* 0x01B6E0 */
    wr16(m, r->a[4] + 0x18u, rd16(m, r->a[4] + 0x18u) + 0x20u);      /* 0x01B6E6 */
    push_long(m, r, 0x01B6F2u);                                      /* 0x01B6EC jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, r->a[4] + 0x28u))); /* 0x01B6F2 */
    r->d[0] = rd32(m, r->a[4] + 0x40u);                              /* 0x01B6F6 */
    r->d[0] = divs_word(r->d[0], (int16_t)r->d[2]);                  /* 0x01B6FA */
    r->d[1] = rd32(m, r->a[5] - 0x2968u);                            /* 0x01B6FC */
    r->d[1] = divs_word(r->d[1], (int16_t)r->d[2]);                  /* 0x01B700 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[0]));                /* 0x01B702 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - r->d[1]));      /* 0x01B704 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 0x70u));        /* 0x01B706 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[0]));                /* 0x01B70A */
    r->d[6] = set_word(r->d[6], (uint16_t)(0u - r->d[6]));           /* 0x01B70C */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - r->d[1]));      /* 0x01B70E */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 0x70u));        /* 0x01B710 */
    r->d[4] = set_word(r->d[4], (uint16_t)(0x108u));                 /* 0x01B714 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - r->d[6]));      /* 0x01B718 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                     /* 0x01B71A */
    r->d[4] &= 0x1FF0000u;                                           /* 0x01B71C */
    r->d[5] = set_word(r->d[5], (uint16_t)(0x108u));                 /* 0x01B722 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - r->d[7]));      /* 0x01B726 */
    r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);                     /* 0x01B728 */
    r->d[5] &= 0x1FF0000u;                                           /* 0x01B72A */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                     /* 0x01B730 */
    r->d[2] = set_word(r->d[2], (uint16_t)(0u));                     /* 0x01B732 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] / (int32_t)0x300u);        /* 0x01B734 */
    r->d[3] = r->d[2];                                               /* 0x01B73C */
    r->d[3] = 0u - r->d[3];                                          /* 0x01B73E */
    r->d[3] += 0x10000u;                                             /* 0x01B740 */
    r->d[2] -= 0x10000u;                                             /* 0x01B746 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x1FFu));                 /* 0x01B74C */
    if ((uint8_t)rd8(m, r->a[5] - 0x5D51u) != 0u)                    /* 0x01B750..0x01B754 */
        goto L_01B7BE;
    r->a[1] = rd32(m, r->a[5] - 0x5CC0u);                            /* 0x01B758 */
    if ((int16_t)r->d[6] < 0)                                        /* 0x01B75C..0x01B75E */
        goto L_01B778;
    if ((uint16_t)r->d[6] == 0u)                                     /* 0x01B760 */
        goto L_01B778;
    r->a[0] = r->a[1];                                               /* 0x01B762 */
    r->a[1] = r->a[1] + (uint32_t)(int16_t)r->d[6] * 2u;             /* 0x01B764 */
    r->a[2] = r->a[1];                                               /* 0x01B768 */

L_01B76A:
    r->d[4] -= r->d[2];                                              /* 0x01B76A */
    r->d[0] = r->d[4];                                               /* 0x01B76C */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x01B76E */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & r->d[1]));      /* 0x01B770 */
    r->a[2] -= 2u;                                                   /* 0x01B772 */
    wr16(m, r->a[2], r->d[0]);
    if (r->a[2] > r->a[0])                                           /* 0x01B774..0x01B776 */
        goto L_01B76A;

L_01B778:
    r->a[0] = r->a[1];                                               /* 0x01B778 */
    if ((uint16_t)r->d[7] <= (uint16_t)0xE0u)                        /* 0x01B77A..0x01B77E */
        goto L_01B784;
    r->d[7] = set_word(r->d[7], (uint16_t)(0xE0u));                  /* 0x01B780 */

L_01B784:
    r->a[1] = rd32(m, r->a[5] - 0x5CC0u);                            /* 0x01B784 */
    r->a[1] = r->a[1] + (uint32_t)(int16_t)r->d[7] * 2u;             /* 0x01B788 */
    r->d[0] = r->a[0];                                               /* 0x01B78C */
    r->d[0] -= rd32(m, r->a[5] - 0x5CC0u);                           /* 0x01B78E */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 1u)); /* 0x01B792 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - r->d[0]));           /* 0x01B794 */

L_01B796:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & r->d[1]));      /* 0x01B796 */
    wr16(m, r->a[0], r->d[0]);                                       /* 0x01B798 */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x01B79A */
    if (r->a[0] < r->a[1])                                           /* 0x01B79C..0x01B79E */
        goto L_01B796;
    r->a[0] = r->a[1];                                               /* 0x01B7A0 */
    r->a[1] = rd32(m, r->a[5] - 0x5CC0u);                            /* 0x01B7A2 */
    r->a[1] = r->a[1] + 0x1C0u;                                      /* 0x01B7A6 */
    if (r->a[0] >= r->a[1])                                          /* 0x01B7AA..0x01B7AC */
        goto L_01B7BC;

L_01B7AE:
    r->d[0] = r->d[5];                                               /* 0x01B7AE */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x01B7B0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & r->d[1]));      /* 0x01B7B2 */
    wr16(m, r->a[0], r->d[0]);                                       /* 0x01B7B4 */
    r->a[0] += 2u;
    r->d[5] -= r->d[3];                                              /* 0x01B7B6 */
    if (r->a[0] < r->a[1])                                           /* 0x01B7B8..0x01B7BA */
        goto L_01B7AE;

L_01B7BC:
    r->a[7] += 4u;                                                   /* 0x01B7BC */
    return 0;

L_01B7BE:
    r->d[4] = 0u - r->d[4];                                          /* 0x01B7BE */
    r->d[5] = 0u - r->d[5];                                          /* 0x01B7C0 */
    r->a[1] = rd32(m, r->a[5] - 0x5CC0u);                            /* 0x01B7C2 */
    if ((int16_t)r->d[6] < 0)                                        /* 0x01B7C6..0x01B7C8 */
        goto L_01B7E2;
    if ((uint16_t)r->d[6] == 0u)                                     /* 0x01B7CA */
        goto L_01B7E2;
    r->a[0] = r->a[1];                                               /* 0x01B7CC */
    r->a[1] = r->a[1] + (uint32_t)(int16_t)r->d[6] * 2u;             /* 0x01B7CE */
    r->a[2] = r->a[1];                                               /* 0x01B7D2 */

L_01B7D4:
    r->d[0] = r->d[4];                                               /* 0x01B7D4 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x01B7D6 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & r->d[1]));      /* 0x01B7D8 */
    r->a[2] -= 2u;                                                   /* 0x01B7DA */
    wr16(m, r->a[2], r->d[0]);
    r->d[4] += r->d[2];                                              /* 0x01B7DC */
    if (r->a[2] > r->a[0])                                           /* 0x01B7DE..0x01B7E0 */
        goto L_01B7D4;

L_01B7E2:
    r->a[0] = r->a[1];                                               /* 0x01B7E2 */
    if ((uint16_t)r->d[7] <= (uint16_t)0xE0u)                        /* 0x01B7E4..0x01B7E8 */
        goto L_01B7EE;
    r->d[7] = set_word(r->d[7], (uint16_t)(0xE0u));                  /* 0x01B7EA */

L_01B7EE:
    r->a[1] = rd32(m, r->a[5] - 0x5CC0u);                            /* 0x01B7EE */
    r->a[1] = r->a[1] + (uint32_t)(int16_t)r->d[7] * 2u;             /* 0x01B7F2 */
    r->d[0] = r->a[0];                                               /* 0x01B7F6 */
    r->d[0] -= rd32(m, r->a[5] - 0x5CC0u);                           /* 0x01B7F8 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 1u)); /* 0x01B7FC */

L_01B7FE:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & r->d[1]));      /* 0x01B7FE */
    wr16(m, r->a[0], r->d[0]);                                       /* 0x01B800 */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 1u));           /* 0x01B802 */
    if (r->a[0] < r->a[1])                                           /* 0x01B804..0x01B806 */
        goto L_01B7FE;
    r->a[0] = r->a[1];                                               /* 0x01B808 */
    r->a[1] = rd32(m, r->a[5] - 0x5CC0u);                            /* 0x01B80A */
    r->a[1] = r->a[1] + 0x1C0u;                                      /* 0x01B80E */
    if (r->a[0] >= r->a[1])                                          /* 0x01B812..0x01B814 */
        goto L_01B824;

L_01B816:
    r->d[5] += r->d[3];                                              /* 0x01B816 */
    r->d[0] = r->d[5];                                               /* 0x01B818 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x01B81A */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & r->d[1]));      /* 0x01B81C */
    wr16(m, r->a[0], r->d[0]);                                       /* 0x01B81E */
    r->a[0] += 2u;
    if (r->a[0] < r->a[1])                                           /* 0x01B820..0x01B822 */
        goto L_01B816;

L_01B824:
    r->a[7] += 4u;                                                   /* 0x01B824 */
    return 0;

L_01B826:
    wr8(m, r->a[4] + 0x30u, 0u);                                     /* 0x01B826 */
    wr32(m, r->a[4], 0u);                                            /* 0x01B82A */
    r->a[7] += 4u;                                                   /* 0x01B82C */
    return 0;
}

/* ROM 0x01BA44: Scroll layer handler. */
static int sub_01BA44(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01BA4Au);                                      /* 0x01BA44 jsr $13000.l */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x103u);                                /* 0x01BA4A */
    r->d[0] = 0x20000u;                                              /* 0x01BA50 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xAAABu));                /* 0x01BA56 */
    r->a[0] = 0x1BB6Cu;                                              /* 0x01BA5A */
    push_long(m, r, 0x01BA64u);                                      /* 0x01BA5E jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0u);                                     /* 0x01BA64 */
    wr32(m, r->a[4], 0x1BA6Eu);                                      /* 0x01BA68 */
    return sub_01BA6E(m, r);
}

/* ROM 0x01BA6E: Scroll layer handler. */
static int sub_01BA6E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01BA74u);                                      /* 0x01BA6E jsr $12b24.l */
    if (Gl_012B24(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F58u, rd16(m, r->a[5] - 0x7F58u) + 8u);     /* 0x01BA74 */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) + 8u);         /* 0x01BA78 */
    push_long(m, r, 0x01BA82u);                                      /* 0x01BA7C jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x01BA82 */
    return 0;
}

/* ROM 0x01BA84: Scroll layer handler. */
static int sub_01BA84(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01BA8Au);                                      /* 0x01BA84 jsr $13024.l */
    if (Gl_013024(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x103u);                                /* 0x01BA8A */
    r->d[0] = 0x14000u;                                              /* 0x01BA90 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xAAABu));                /* 0x01BA96 */
    r->a[0] = 0x1BC16u;                                              /* 0x01BA9A */
    push_long(m, r, 0x01BAA4u);                                      /* 0x01BA9E jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x01BAA4 */
    wr8(m, r->a[4] + 0x40u, 0u);                                     /* 0x01BAA8 */
    wr32(m, r->a[4], 0x1BAB2u);                                      /* 0x01BAAC */
    return sub_01BAB2(m, r);
}

/* ROM 0x01BAB2: Scroll layer handler. */
static int sub_01BAB2(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[4] + 0x10u);                              /* 0x01BAB2 */
    r->d[0] += rd32(m, r->a[5] - 0x3CFCu);                           /* 0x01BAB6 */
    if ((int32_t)r->d[0] <= (int32_t)0x1F000u)                       /* 0x01BABA..0x01BAC0 */
        goto L_01BADE;
    r->d[0] = 0x1F000u;                                              /* 0x01BAC2 */
    if ((int8_t)rd8(m, r->a[4] + 0x40u) < 0)                         /* 0x01BAC8..0x01BACC */
        goto L_01BADE;
    push_word(m, r, 0x55u);                                          /* 0x01BACE */
    push_long(m, r, 0x01BAD8u);                                      /* 0x01BAD2 jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                   /* 0x01BAD8 */
    wr8(m, r->a[4] + 0x40u, 0xFFu);                                  /* 0x01BADA */

L_01BADE:
    wr32(m, r->a[4] + 0x10u, r->d[0]);                               /* 0x01BADE */
    push_long(m, r, 0x01BAE8u);                                      /* 0x01BAE2 jsr $12b24.l */
    if (Gl_012B24(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F50u, rd16(m, r->a[5] - 0x7F50u) + 8u);     /* 0x01BAE8 */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) + 8u);         /* 0x01BAEC */
    push_long(m, r, 0x01BAF6u);                                      /* 0x01BAF0 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x01BAF6 */
    return 0;
}

/* ROM 0x01BAF8: Scroll layer handler. */
static int sub_01BAF8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01BAFEu);                                      /* 0x01BAF8 jsr $13048.l */
    if (Gl_013048(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x103u);                                /* 0x01BAFE */
    r->d[0] = 0x8000u;                                               /* 0x01BB04 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xAAABu));                /* 0x01BB0A */
    r->a[0] = 0x1BB6Cu;                                              /* 0x01BB0E */
    push_long(m, r, 0x01BB18u);                                      /* 0x01BB12 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x01BB18 */
    wr8(m, r->a[4] + 0x40u, 0u);                                     /* 0x01BB1C */
    wr32(m, r->a[4], 0x1BB26u);                                      /* 0x01BB20 */
    return sub_01BB26(m, r);
}

/* ROM 0x01BB26: Scroll layer handler. */
static int sub_01BB26(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[4] + 0x10u);                              /* 0x01BB26 */
    r->d[0] += rd32(m, r->a[5] - 0x3CFCu);                           /* 0x01BB2A */
    if ((int32_t)r->d[0] <= (int32_t)0x1E000u)                       /* 0x01BB2E..0x01BB34 */
        goto L_01BB52;
    r->d[0] = 0x1E000u;                                              /* 0x01BB36 */
    if ((int8_t)rd8(m, r->a[4] + 0x40u) < 0)                         /* 0x01BB3C..0x01BB40 */
        goto L_01BB52;
    push_word(m, r, 0x55u);                                          /* 0x01BB42 */
    push_long(m, r, 0x01BB4Cu);                                      /* 0x01BB46 jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                   /* 0x01BB4C */
    wr8(m, r->a[4] + 0x40u, 0xFFu);                                  /* 0x01BB4E */

L_01BB52:
    wr32(m, r->a[4] + 0x10u, r->d[0]);                               /* 0x01BB52 */
    push_long(m, r, 0x01BB5Cu);                                      /* 0x01BB56 jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F48u, rd16(m, r->a[5] - 0x7F48u) + 8u);     /* 0x01BB5C */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) + 8u);         /* 0x01BB60 */
    push_long(m, r, 0x01BB6Au);                                      /* 0x01BB64 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x01BB6A */
    return 0;
}

/* ROM 0x01CF12: Scroll layer handler. */
static int sub_01CF12(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x01CF12 */
    r->d[0] = 0x30000u;                                              /* 0x01CF18 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x01CF1E */
    r->a[0] = 0x1D43Au;                                              /* 0x01CF22 */
    push_long(m, r, 0x01CF2Cu);                                      /* 0x01CF26 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x01CF2C */
    wr32(m, r->a[4] + 0x50u, 0x1D1BCu);                              /* 0x01CF30 */
    wr32(m, r->a[4], 0x1CF3Eu);                                      /* 0x01CF38 */
    return sub_01CF3E(m, r);
}

/* ROM 0x01CF3E: Scroll layer handler. */
static int sub_01CF3E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01CF44u);                                      /* 0x01CF3E jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F58u, rd16(m, r->a[5] - 0x7F58u) - 8u);     /* 0x01CF44 */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) - 8u);         /* 0x01CF48 */
    push_long(m, r, 0x01CF52u);                                      /* 0x01CF4C jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    if (rd32(m, rd32(m, r->a[4] + 0x1Cu) + 4u) != 0xD49A8u)          /* 0x01CF52..0x01CF5E */
        goto L_01CF88;
    r->d[0] = 0u;                                                    /* 0x01CF60 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, rd32(m, r->a[4] + 0x50u))); /* 0x01CF62 */
    if ((int8_t)r->d[0] < 0)                                         /* 0x01CF68 */
        goto L_01CF8A;
    wr32(m, r->a[4] + 0x50u, rd32(m, r->a[4] + 0x50u) + 1u);         /* 0x01CF6A */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, 0x1D1CAu + (uint32_t)(int16_t)r->d[0] * 4u)); /* 0x01CF6E */
    push_long(m, r, rd32(m, 0x1D024u + (uint32_t)(int16_t)r->d[0] * 4u)); /* 0x01CF76 */
    push_word(m, r, 1u);                                             /* 0x01CF7C */
    push_long(m, r, 0x01CF86u);                                      /* 0x01CF80 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01CF86 */

L_01CF88:
    r->a[7] += 4u;                                                   /* 0x01CF88 */
    return 0;

L_01CF8A:
    wr32(m, r->a[4] + 0x1Cu, 0x1D49Au);                              /* 0x01CF8A */
    wr32(m, r->a[4], 0x1CF9Au);                                      /* 0x01CF92 */
    r->a[7] += 4u;                                                   /* 0x01CF98 */
    return 0;
}

/* ROM 0x01D030: Scroll layer handler. */
static int sub_01D030(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01D036u);                                      /* 0x01D030 jsr $13024.l */
    if (Gl_013024(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x01D036 */
    r->d[0] = 0x20000u;                                              /* 0x01D03C */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x01D042 */
    r->a[0] = 0x1D21Au;                                              /* 0x01D046 */
    push_long(m, r, 0x01D050u);                                      /* 0x01D04A jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x01D050 */
    return sub_01D0A0(m, r);                                         /* 0x01D054 */
}

/* ROM 0x01D056: Scroll layer handler. */
static int sub_01D056(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01D05Cu);                                      /* 0x01D056 jsr $13048.l */
    if (Gl_013048(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x01D05C */
    r->d[0] = 0x18000u;                                              /* 0x01D062 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x01D068 */
    r->a[0] = 0x1D21Au;                                              /* 0x01D06C */
    push_long(m, r, 0x01D076u);                                      /* 0x01D070 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x01D076 */
    return sub_01D0A0(m, r);                                         /* 0x01D07A */
}

/* ROM 0x01D07C: Scroll layer handler. */
static int sub_01D07C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01D082u);                                      /* 0x01D07C jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x01D082 */
    r->d[0] = 0x10000u;                                              /* 0x01D088 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x01D08E */
    r->a[0] = 0x1D21Au;                                              /* 0x01D092 */
    push_long(m, r, 0x01D09Cu);                                      /* 0x01D096 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x01D09C */
    return sub_01D0A0(m, r);
}

/* ROM 0x01D0A0: Shared layer update. */
static int sub_01D0A0(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x50u, 0x1D1BCu);                              /* 0x01D0A0 */
    wr32(m, r->a[4], 0x1D0AEu);                                      /* 0x01D0A8 */
    return sub_01D0AE(m, r);
}

/* ROM 0x01D0AE: Scroll layer handler. */
static int sub_01D0AE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01D0B4u);                                      /* 0x01D0AE jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[4] + 4u)));  /* 0x01D0B4 */
    r->a[0] = rd32(m, 0x1D20Au + (uint32_t)(int16_t)r->d[0] * 4u);   /* 0x01D0B8 */
    wr16(m, r->a[0], rd16(m, r->a[0]) - 8u);                         /* 0x01D0BE */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) - 8u);         /* 0x01D0C0 */
    push_long(m, r, 0x01D0CAu);                                      /* 0x01D0C4 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    if (rd32(m, rd32(m, r->a[4] + 0x1Cu) + 4u) != 0xD49A8u)          /* 0x01D0CA..0x01D0D6 */
        goto L_01D0F8;
    r->d[0] = 0u;                                                    /* 0x01D0D8 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, rd32(m, r->a[4] + 0x50u))); /* 0x01D0DA */
    if ((int8_t)r->d[0] < 0)                                         /* 0x01D0E0 */
        goto L_01D0FA;
    wr32(m, r->a[4] + 0x50u, rd32(m, r->a[4] + 0x50u) + 1u);         /* 0x01D0E2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, r->a[4] + 4u)));  /* 0x01D0E6 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x01D0EA */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x01D0EC */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[1]));      /* 0x01D0EE */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, 0x1D1CAu + (uint32_t)(int16_t)r->d[0] * 4u)); /* 0x01D0F0 */

L_01D0F8:
    r->a[7] += 4u;                                                   /* 0x01D0F8 */
    return 0;

L_01D0FA:
    wr32(m, r->a[4] + 0x1Cu, 0x1D234u);                              /* 0x01D0FA */
    wr32(m, r->a[4], 0x1D10Au);                                      /* 0x01D102 */
    r->a[7] += 4u;                                                   /* 0x01D108 */
    return 0;
}

/* ROM 0x01D10A: Scroll layer handler. */
static int sub_01D10A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01D110u);                                      /* 0x01D10A jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[4] + 4u)));  /* 0x01D110 */
    r->a[0] = rd32(m, 0x1D20Au + (uint32_t)(int16_t)r->d[0] * 4u);   /* 0x01D114 */
    wr16(m, r->a[0], rd16(m, r->a[0]) - 8u);                         /* 0x01D11A */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) - 8u);         /* 0x01D11C */
    push_long(m, r, 0x01D126u);                                      /* 0x01D120 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    if (rd32(m, r->a[4] + 0x1Cu) == 0x1D258u)                        /* 0x01D126..0x01D12E */
        goto L_01D132;
    r->a[7] += 4u;                                                   /* 0x01D130 */
    return 0;

L_01D132:
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[4] + 4u)));  /* 0x01D132 */
    push_long(m, r, rd32(m, 0x1D14Cu + (uint32_t)(int16_t)r->d[0] * 4u)); /* 0x01D136 */
    /* nop */                                                        /* 0x01D13A */
    push_word(m, r, 1u);                                             /* 0x01D13C */
    push_long(m, r, 0x01D146u);                                      /* 0x01D140 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01D146 */
    wr8(m, r->a[4] + 0x30u, 0u);                                     /* 0x01D148 */
    wr32(m, r->a[4], 0u);                                            /* 0x01D14C */
    r->a[7] += 4u;                                                   /* 0x01D14E */
    return 0;
}

/* ROM 0x01D598: Scroll layer handler. */
static int sub_01D598(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01D59Eu);                                      /* 0x01D598 jsr $13024.l */
    if (Gl_013024(m, r) < 0)
        return -1;
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x01D59E */
    wr32(m, r->a[4] + 0x44u, 0x30000u);                              /* 0x01D5A2 */
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x01D5AA */
    r->d[0] = 0x30000u;                                              /* 0x01D5B0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x01D5B6 */
    r->a[0] = 0x1D688u;                                              /* 0x01D5BA */
    push_long(m, r, 0x01D5C4u);                                      /* 0x01D5BE jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x01D5C4 */
    wr32(m, r->a[4] + 0x48u, 0x1D636u);                              /* 0x01D5C8 */
    r->a[0] = rd32(m, r->a[4] + 0x48u);                              /* 0x01D5D0 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0] + 2u));                 /* 0x01D5D4 */
    wr16(m, r->a[4] + 0x4Cu, 0u);                                    /* 0x01D5DA */
    wr32(m, r->a[4], 0x1D5E4u);                                      /* 0x01D5DE */
    return sub_01D5E4(m, r);
}

/* ROM 0x01D5E4: Scroll layer handler. */
static int sub_01D5E4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01D5E8u);                                      /* 0x01D5E4 jsr $1d9f0(pc) */
    if (Gl_01D9F0(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F50u, rd16(m, r->a[5] - 0x7F50u) - 8u);     /* 0x01D5E8 */
    wr16(m, r->a[4] + 0x32u, rd16(m, r->a[4] + 0x32u) - 8u);         /* 0x01D5EC */
    push_long(m, r, 0x01D5F6u);                                      /* 0x01D5F0 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    if (rd32(m, rd32(m, r->a[4] + 0x1Cu) + 4u) == 0xD59AEu)          /* 0x01D5F6..0x01D602 */
        goto L_01D606;
    r->a[7] += 4u;                                                   /* 0x01D604 */
    return 0;

L_01D606:
    wr16(m, r->a[4] + 0x4Cu, rd16(m, r->a[4] + 0x4Cu) + 1u);         /* 0x01D606 */
    r->a[0] = rd32(m, r->a[4] + 0x48u);                              /* 0x01D60A */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[0])));       /* 0x01D60E */
    if ((uint16_t)r->d[0] <= (uint16_t)rd16(m, r->a[4] + 0x4Cu))     /* 0x01D610..0x01D614 */
        goto L_01D61E;

L_01D616:
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0] + 2u));                 /* 0x01D616 */
    r->a[7] += 4u;                                                   /* 0x01D61C */
    return 0;

L_01D61E:
    wr16(m, r->a[4] + 0x4Cu, 0u);                                    /* 0x01D61E */
    if ((int16_t)rd16(m, r->a[0] + 6u) < 0)                          /* 0x01D622..0x01D626 */
        goto L_01D616;
    r->a[0] += 6u;                                                   /* 0x01D628 */
    wr32(m, r->a[4] + 0x48u, r->a[0]);                               /* 0x01D62A */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0] + 2u));                 /* 0x01D62E */
    r->a[7] += 4u;                                                   /* 0x01D634 */
    return 0;
}

/* ROM 0x01DA50: Scroll layer handler. */
static int sub_01DA50(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01DA56u);                                      /* 0x01DA50 jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x01DA56 */
    wr32(m, r->a[4] + 0x44u, 0x8000u);                               /* 0x01DA5A */
    wr16(m, r->a[4] + 0x16u, 0x203u);                                /* 0x01DA62 */
    r->d[0] = 0x8000u;                                               /* 0x01DA68 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x5556u));                /* 0x01DA6E */
    r->a[0] = 0x1DEA0u;                                              /* 0x01DA72 */
    push_long(m, r, 0x01DA7Cu);                                      /* 0x01DA76 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x01DA7C */
    wr32(m, r->a[4] + 0x48u, 0x1DB5Cu);                              /* 0x01DA80 */
    return sub_01DA88(m, r);
}

/* ROM 0x01DA88: Scroll layer handler. */
static int sub_01DA88(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[4] + 0x48u);                              /* 0x01DA88 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0] + 2u));                 /* 0x01DA8C */
    wr16(m, r->a[4] + 0x4Cu, 0u);                                    /* 0x01DA92 */
    wr32(m, r->a[4], 0x1DA9Cu);                                      /* 0x01DA96 */
    return sub_01DA9C(m, r);
}

/* ROM 0x01DA9C: Scroll layer handler. */
static int sub_01DA9C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01DAA0u);                                      /* 0x01DA9C jsr $1d9f0(pc) */
    if (Gl_01D9F0(m, r) < 0)
        return -1;
    push_long(m, r, 0x01DAA6u);                                      /* 0x01DAA0 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    if (rd32(m, rd32(m, r->a[4] + 0x1Cu) + 4u) == 0xD59AEu)          /* 0x01DAA6..0x01DAB2 */
        goto L_01DAB6;
    r->a[7] += 4u;                                                   /* 0x01DAB4 */
    return 0;

L_01DAB6:
    wr16(m, r->a[4] + 0x4Cu, rd16(m, r->a[4] + 0x4Cu) + 1u);         /* 0x01DAB6 */
    r->a[0] = rd32(m, r->a[4] + 0x48u);                              /* 0x01DABA */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[0])));       /* 0x01DABE */
    if ((uint16_t)r->d[0] <= (uint16_t)rd16(m, r->a[4] + 0x4Cu))     /* 0x01DAC0..0x01DAC4 */
        goto L_01DACE;

L_01DAC6:
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0] + 2u));                 /* 0x01DAC6 */
    r->a[7] += 4u;                                                   /* 0x01DACC */
    return 0;

L_01DACE:
    wr16(m, r->a[4] + 0x4Cu, 0u);                                    /* 0x01DACE */
    if ((uint16_t)rd16(m, r->a[0] + 6u) == (uint16_t)0xFFFEu)        /* 0x01DAD2..0x01DAD8 */
        goto L_01DAEE;
    if ((int16_t)rd16(m, r->a[0] + 6u) < 0)                          /* 0x01DADA..0x01DADE */
        goto L_01DAC6;
    r->a[0] += 6u;                                                   /* 0x01DAE0 */
    wr32(m, r->a[4] + 0x48u, r->a[0]);                               /* 0x01DAE2 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0] + 2u));                 /* 0x01DAE6 */
    r->a[7] += 4u;                                                   /* 0x01DAEC */
    return 0;

L_01DAEE:
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x01DAEE */
    wr32(m, r->a[4] + 0x10u, 0xFFFF8000u);                           /* 0x01DAF2 */
    wr16(m, r->a[4] + 0x28u, 0x80u);                                 /* 0x01DAFA */
    push_long(m, r, 0x1DB1Cu);                                       /* 0x01DB00 */
    push_word(m, r, 1u);                                             /* 0x01DB06 */
    push_long(m, r, 0x01DB10u);                                      /* 0x01DB0A jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x01DB10 */
    wr32(m, r->a[4], 0x1DB1Au);                                      /* 0x01DB12 */
    r->a[7] += 4u;                                                   /* 0x01DB18 */
    return 0;
}

/* ROM 0x01DB1A: Scroll layer handler. */
static int sub_01DB1A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                   /* 0x01DB1A */
    return 0;
}

/* ROM 0x01DBB4: Scroll layer handler. */
static int sub_01DBB4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01DBBAu);                                      /* 0x01DBB4 jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x01DBBA */
    wr32(m, r->a[4] + 0x44u, 0x10000u);                              /* 0x01DBBE */
    wr16(m, r->a[4] + 0x16u, 0x102u);                                /* 0x01DBC6 */
    r->d[0] = 0x10000u;                                              /* 0x01DBCC */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x8000u));                /* 0x01DBD2 */
    r->a[0] = 0x1DBF6u;                                              /* 0x01DBD6 */
    push_long(m, r, 0x01DBE0u);                                      /* 0x01DBDA jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0u);                                     /* 0x01DBE0 */
    wr32(m, r->a[4], 0x1DBEAu);                                      /* 0x01DBE4 */
    return sub_01DBEA(m, r);
}

/* ROM 0x01DBEA: Scroll layer handler. */
static int sub_01DBEA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01DBEEu);                                      /* 0x01DBEA jsr $1d9f0(pc) */
    if (Gl_01D9F0(m, r) < 0)
        return -1;
    push_long(m, r, 0x01DBF4u);                                      /* 0x01DBEE jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x01DBF4 */
    return 0;
}

/* ROM 0x01DC8E: Scroll layer handler. */
static int sub_01DC8E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01DC94u);                                      /* 0x01DC8E jsr $13048.l */
    if (Gl_013048(m, r) < 0)
        return -1;
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x01DC94 */
    wr32(m, r->a[4] + 0x44u, 0x10000u);                              /* 0x01DC98 */
    wr16(m, r->a[4] + 0x16u, 0x102u);                                /* 0x01DCA0 */
    r->d[0] = 0x10000u;                                              /* 0x01DCA6 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x8000u));                /* 0x01DCAC */
    r->a[0] = 0x1E31Eu;                                              /* 0x01DCB0 */
    push_long(m, r, 0x01DCBAu);                                      /* 0x01DCB4 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x01DCBA */
    wr32(m, r->a[4] + 0x48u, 0x1DD24u);                              /* 0x01DCBE */
    return sub_01DCC6(m, r);
}

/* ROM 0x01DCC6: Scroll layer handler. */
static int sub_01DCC6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[4] + 0x48u);                              /* 0x01DCC6 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0] + 2u));                 /* 0x01DCCA */
    wr16(m, r->a[4] + 0x4Cu, 0u);                                    /* 0x01DCD0 */
    wr32(m, r->a[4], 0x1DCDAu);                                      /* 0x01DCD4 */
    return sub_01DCDA(m, r);
}

/* ROM 0x01DCDA: Scroll layer handler. */
static int sub_01DCDA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01DCDEu);                                      /* 0x01DCDA jsr $1d9f0(pc) */
    if (Gl_01D9F0(m, r) < 0)
        return -1;
    push_long(m, r, 0x01DCE4u);                                      /* 0x01DCDE jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    if (rd32(m, rd32(m, r->a[4] + 0x1Cu) + 4u) == 0xD59AEu)          /* 0x01DCE4..0x01DCF0 */
        goto L_01DCF4;
    r->a[7] += 4u;                                                   /* 0x01DCF2 */
    return 0;

L_01DCF4:
    wr16(m, r->a[4] + 0x4Cu, rd16(m, r->a[4] + 0x4Cu) + 1u);         /* 0x01DCF4 */
    r->a[0] = rd32(m, r->a[4] + 0x48u);                              /* 0x01DCF8 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[0])));       /* 0x01DCFC */
    if ((uint16_t)r->d[0] <= (uint16_t)rd16(m, r->a[4] + 0x4Cu))     /* 0x01DCFE..0x01DD02 */
        goto L_01DD0C;

L_01DD04:
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0] + 2u));                 /* 0x01DD04 */
    r->a[7] += 4u;                                                   /* 0x01DD0A */
    return 0;

L_01DD0C:
    wr16(m, r->a[4] + 0x4Cu, 0u);                                    /* 0x01DD0C */
    if ((int16_t)rd16(m, r->a[0] + 6u) < 0)                          /* 0x01DD10..0x01DD14 */
        goto L_01DD04;
    r->a[0] += 6u;                                                   /* 0x01DD16 */
    wr32(m, r->a[4] + 0x48u, r->a[0]);                               /* 0x01DD18 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0] + 2u));                 /* 0x01DD1C */
    r->a[7] += 4u;                                                   /* 0x01DD22 */
    return 0;
}

/* ROM 0x01DDDE: Scroll layer handler. */
static int sub_01DDDE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[4] + 0x48u);                              /* 0x01DDDE */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0] + 2u));                 /* 0x01DDE2 */
    wr16(m, r->a[4] + 0x4Cu, 0u);                                    /* 0x01DDE8 */
    wr32(m, r->a[4], 0x1DDF2u);                                      /* 0x01DDEC */
    return sub_01DDF2(m, r);
}

/* ROM 0x01DDF2: Scroll layer handler. */
static int sub_01DDF2(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01DDF6u);                                      /* 0x01DDF2 jsr $1d9f0(pc) */
    if (Gl_01D9F0(m, r) < 0)
        return -1;
    push_long(m, r, 0x01DDFCu);                                      /* 0x01DDF6 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    if (rd32(m, rd32(m, r->a[4] + 0x1Cu) + 4u) == 0xD59AEu)          /* 0x01DDFC..0x01DE08 */
        goto L_01DE0C;
    r->a[7] += 4u;                                                   /* 0x01DE0A */
    return 0;

L_01DE0C:
    wr16(m, r->a[4] + 0x4Cu, rd16(m, r->a[4] + 0x4Cu) + 1u);         /* 0x01DE0C */
    r->a[0] = rd32(m, r->a[4] + 0x48u);                              /* 0x01DE10 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[0])));       /* 0x01DE14 */
    if ((uint16_t)r->d[0] <= (uint16_t)rd16(m, r->a[4] + 0x4Cu))     /* 0x01DE16..0x01DE1A */
        goto L_01DE24;

L_01DE1C:
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0] + 2u));                 /* 0x01DE1C */
    r->a[7] += 4u;                                                   /* 0x01DE22 */
    return 0;

L_01DE24:
    wr16(m, r->a[4] + 0x4Cu, 0u);                                    /* 0x01DE24 */
    if ((int16_t)rd16(m, r->a[0] + 6u) < 0)                          /* 0x01DE28..0x01DE2C */
        goto L_01DE1C;
    r->a[0] += 6u;                                                   /* 0x01DE2E */
    wr32(m, r->a[4] + 0x48u, r->a[0]);                               /* 0x01DE30 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0] + 2u));                 /* 0x01DE34 */
    r->a[7] += 4u;                                                   /* 0x01DE3A */
    return 0;
}

/* ROM 0x0201D2: Scroll layer handler. */
static int sub_0201D2(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = r->a[5] - 0x7F1Eu;                                     /* 0x0201D2 */

L_0201D6:
    r->d[0] = rd32(m, r->a[4] + 0x10u);                              /* 0x0201D6 */
    r->d[0] -= rd32(m, r->a[5] - 0x2950u);                           /* 0x0201DA */
    wr32(m, r->a[4] + 0x10u, r->d[0]);                               /* 0x0201DE */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8u);                    /* 0x0201E2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x100u));       /* 0x0201E4 */
    wr16(m, r->a[4] + 0x28u, r->d[0]);                               /* 0x0201E8 */
    r->d[7] = rd32(m, r->a[4] + 0x10u);                              /* 0x0201EC */
    if ((int32_t)r->d[7] > (int32_t)0xFFFF4000u)                     /* 0x0201F0..0x0201F6 */
        goto L_020248;
    if ((int8_t)rd8(m, r->a[5] - 0x5D1Cu) >= 0)                      /* 0x0201F8..0x0201FC */
        goto L_020206;
    if ((int16_t)rd16(m, r->a[5] - 0x5CE4u) < 0)                     /* 0x0201FE..0x020202 */
        goto L_0202A6;

L_020206:
    wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + 0x40000u);   /* 0x020206 */
    r->d[1] = 0x1Eu;                                                 /* 0x02020E */
    r->a[0] = 0x136CEu;                                              /* 0x020210 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[4] + 0x48u))); /* 0x020216 */
    push_long(m, r, 0x020220u);                                      /* 0x02021A jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x4Au, 0xC0u);                                 /* 0x020220 */
    r->a[0] = r->a[2];                                               /* 0x020226 */
    r->d[0] = 4u;                                                    /* 0x020228 */
    r->d[1] = 3u;                                                    /* 0x02022A */

L_02022C:
    wr16(m, r->a[0], rd16(m, r->a[0]) & 0xFFF0u);                    /* 0x02022C */
    wr16(m, r->a[0], rd16(m, r->a[0]) | r->d[0]);                    /* 0x020230 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 2u));           /* 0x020232 */
    r->a[0] += 2u;                                                   /* 0x020234 */
    if (r->a[0] <= 0x4000E8u)                                        /* 0x020236..0x02023C */
        goto L_020242;
    r->a[0] = r->a[5] - 0x7F1Eu;                                     /* 0x02023E */

L_020242:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x020242 */
    if ((uint16_t)r->d[1] != 0xFFFFu)
        goto L_02022C;
    goto L_0201D6;                                                   /* 0x020246 */

L_020248:
    if ((int32_t)r->d[7] <= (int32_t)0x30000u)                       /* 0x020248..0x02024E */
        goto L_020258;
    wr16(m, r->a[2], rd16(m, r->a[2]) & 0xDFFFu);                    /* 0x020250 */
    goto L_02029E;                                                   /* 0x020254 */

L_020258:
    wr16(m, r->a[2], rd16(m, r->a[2]) | 0x2000u);                    /* 0x020258 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[4] + 4u)));  /* 0x02025C */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x020260 */
    if ((uint16_t)r->d[0] != (uint16_t)rd16(m, r->a[5] - 0x7F62u))   /* 0x020264..0x020268 */
        goto L_02029E;
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[4] + 0x11u))); /* 0x02026A */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint32_t)((int16_t)r->d[0] >> 2u))); /* 0x02026E */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[0]));                /* 0x020270 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint32_t)((int16_t)r->d[1] >> 3u))); /* 0x020272 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[1]));      /* 0x020274 */
    if ((int16_t)r->d[0] >= 0)                                       /* 0x020276 */
        goto L_02027A;
    r->d[0] = 0u;                                                    /* 0x020278 */

L_02027A:
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, r->a[4] + 0x4Au))); /* 0x02027A */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x10u));                  /* 0x02027E */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - r->d[1]));      /* 0x020282 */
    if ((int16_t)r->d[2] >= (int16_t)r->d[0])                        /* 0x020284..0x020286 */
        goto L_02028A;
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[0]));                /* 0x020288 */

L_02028A:
    wr16(m, r->a[4] + 0x4Au, r->d[2]);                               /* 0x02028A */
    r->d[1] = 0x1Eu;                                                 /* 0x02028E */
    r->a[0] = 0x1BFEAu;                                              /* 0x020290 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[4] + 0x48u))); /* 0x020294 */
    push_long(m, r, 0x02029Eu);                                      /* 0x020298 jsr $2d74.l */
    if (Gl_002D74(m, r) < 0)
        return -1;

L_02029E:
    push_long(m, r, 0x0202A4u);                                      /* 0x02029E jsr $12b24.l */
    if (Gl_012B24(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x0202A4 */
    return 0;

L_0202A6:
    wr32(m, r->a[4], 0u);                                            /* 0x0202A6 */
    r->a[7] += 4u;                                                   /* 0x0202A8 */
    return 0;
}

/* ROM 0x021384: Scroll layer handler. */
static int sub_021384(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                   /* 0x021384 */
    return 0;
}

/* ROM 0x0218C8: Scroll layer handler. */
static int sub_0218C8(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x0218C8 */
    wr32(m, r->a[4] + 0x44u, 0x10000u);                              /* 0x0218CC */
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x0218D4 */
    r->d[0] = 0x30000u;                                              /* 0x0218DA */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x0218E0 */
    r->a[0] = 0x2198Au;                                              /* 0x0218E4 */
    push_long(m, r, 0x0218EEu);                                      /* 0x0218E8 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x0218EE */
    push_long(m, r, 0x0218F8u);                                      /* 0x0218F2 jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x4Au, 0xC0u);                                 /* 0x0218F8 */
    wr16(m, r->a[4] + 0x48u, 0x2D04u);                               /* 0x0218FE */
    wr32(m, r->a[4], 0x2190Au);                                      /* 0x021904 */
    return sub_02190A(m, r);
}

/* ROM 0x02190E: Update the tile stream before applying the palette bias. */
static int sub_02190E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[2]);                            /* 0x02190E */
    push_long(m, r, 0x021914u);                          /* 0x021910 */
    if (Gl_021A8C(m, r) < 0)
        return -1;
    push_long(m, r, 0x02191Au);                          /* 0x021914 */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->a[2] = rd32(m, r->a[7]);                          /* 0x02191A */
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[4] + 0x10u);                  /* 0x02191C */
    int32_t depth = (int32_t)r->d[7];
    if (depth <= -0xC000 || depth > 0x30000) {            /* 0x021920..0x021930 */
        wr16(m, r->a[2], rd16(m, r->a[2]) & 0xDFFFu);    /* 0x021932, 0x021982 */
        if (depth <= -0xC000)
            wr32(m, r->a[4], 0u);                        /* 0x021986 */
        goto done;                                       /* 0x021936 */
    }
    wr16(m, r->a[2], rd16(m, r->a[2]) | 0x2000u);        /* 0x02193A */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 4u) & 1u); /* 0x02193E..0x021942 */
    if ((uint16_t)r->d[0] != rd16(m, r->a[5] - 0x7F62u)) /* 0x021946..0x02194A */
        goto done;
    int16_t bias = rd16(m, r->a[4] + 0x11u) - 0x100u;    /* 0x02194C..0x021950 */
    bias >>= 3;                                          /* 0x021954 */
    bias -= bias >> 2;                                   /* 0x021956..0x02195A */
    r->d[0] = bias < 0 ? 0u : set_word(r->d[0], bias);    /* 0x02195C..0x02195E */
    int16_t fade = rd16(m, r->a[4] + 0x4Au) - 8u;        /* 0x021960..0x021964 */
    if (fade < (int16_t)r->d[0])                         /* 0x021966..0x021968 */
        fade = (int16_t)r->d[0];                         /* 0x02196A */
    r->d[2] = set_word(r->d[2], fade);
    wr16(m, r->a[4] + 0x4Au, fade);                      /* 0x02196C */
    r->d[1] = 30u;                                       /* 0x021970 */
    r->a[0] = 0x20660u;                                 /* 0x021972 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x48u)); /* 0x021976 */
    push_long(m, r, 0x021980u);                          /* 0x02197A */
    if (Gl_002D74(m, r) < 0)
        return -1;
done:
    r->a[7] += 4u;                                       /* 0x021980, 0x021988 */
    return 0;
}

/* ROM 0x02190A: Scroll layer handler. */
static int sub_02190A(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = r->a[5] - 0x7F18u;                                     /* 0x02190A */
    return sub_02190E(m, r);
}

/* ROM 0x021AE0: Scroll layer handler. */
static int sub_021AE0(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x021AE0 */
    wr32(m, r->a[4] + 0x44u, 0x20000u);                              /* 0x021AE4 */
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x021AEC */
    r->d[0] = 0x30000u;                                              /* 0x021AF2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x021AF8 */
    r->a[0] = 0x21B2Au;                                              /* 0x021AFC */
    push_long(m, r, 0x021B06u);                                      /* 0x021B00 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x021B06 */
    push_long(m, r, 0x021B10u);                                      /* 0x021B0A jsr $13024.l */
    if (Gl_013024(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x4Au, 0xC0u);                                 /* 0x021B10 */
    wr16(m, r->a[4] + 0x48u, 0x2C84u);                               /* 0x021B16 */
    wr32(m, r->a[4], 0x21B22u);                                      /* 0x021B1C */
    return sub_021B22(m, r);
}

/* ROM 0x021B22: Scroll layer handler. */
static int sub_021B22(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = r->a[5] - 0x7F1Cu;                                     /* 0x021B22 */
    return sub_02190E(m, r);                                          /* 0x021B26 */
}

/* ROM 0x021C5A: Scroll layer handler. */
static int sub_021C5A(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x021C5A */
    wr32(m, r->a[4] + 0x44u, 0x30000u);                              /* 0x021C5E */
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x021C66 */
    r->d[0] = 0x30000u;                                              /* 0x021C6C */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x021C72 */
    r->a[0] = 0x21CA4u;                                              /* 0x021C76 */
    push_long(m, r, 0x021C80u);                                      /* 0x021C7A jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x021C80 */
    push_long(m, r, 0x021C8Au);                                      /* 0x021C84 jsr $13000.l */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x4Au, 0xC0u);                                 /* 0x021C8A */
    wr16(m, r->a[4] + 0x48u, 0x2C04u);                               /* 0x021C90 */
    wr32(m, r->a[4], 0x21C9Cu);                                      /* 0x021C96 */
    return sub_021C9C(m, r);
}

/* ROM 0x021C9C: Scroll layer handler. */
static int sub_021C9C(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = r->a[5] - 0x7F1Eu;                                     /* 0x021C9C */
    return sub_02190E(m, r);                                          /* 0x021CA0 */
}

/* ROM 0x021DE4: Scroll layer handler. */
static int sub_021DE4(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x40u, 0u);                                    /* 0x021DE4 */
    wr32(m, r->a[4] + 0x44u, 0x50000u);                              /* 0x021DE8 */
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x021DF0 */
    r->d[0] = 0x30000u;                                              /* 0x021DF6 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x021DFC */
    r->a[0] = 0x21E2Eu;                                              /* 0x021E00 */
    push_long(m, r, 0x021E0Au);                                      /* 0x021E04 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x021E0A */
    push_long(m, r, 0x021E14u);                                      /* 0x021E0E jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x4Au, 0xC0u);                                 /* 0x021E14 */
    wr16(m, r->a[4] + 0x48u, 0x2D04u);                               /* 0x021E1A */
    wr32(m, r->a[4], 0x21E26u);                                      /* 0x021E20 */
    return sub_021E26(m, r);
}

/* ROM 0x021E26: Scroll layer handler. */
static int sub_021E26(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = r->a[5] - 0x7F18u;                                     /* 0x021E26 */
    return sub_02190E(m, r);                                          /* 0x021E2A */
}

/* ROM 0x021F24: Scroll layer handler. */
static int sub_021F24(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[5] - 0x40E4u);                            /* 0x021F24 */
    r->d[0] &= 0xFFFFu;                                              /* 0x021F28 */
    wr32(m, r->a[4] + 0x40u, r->d[0]);                               /* 0x021F2E */
    wr32(m, r->a[4] + 0x44u, 0x50000u);                              /* 0x021F32 */
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x021F3A */
    r->d[0] = 0x30000u;                                              /* 0x021F40 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x021F46 */
    r->a[0] = 0x22040u;                                              /* 0x021F4A */
    push_long(m, r, 0x021F54u);                                      /* 0x021F4E jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x021F54 */
    push_long(m, r, 0x021F5Eu);                                      /* 0x021F58 jsr $13024.l */
    if (Gl_013024(m, r) < 0)
        return -1;
    wr32(m, r->a[4] + 0x60u, 0u);                                    /* 0x021F5E */
    wr32(m, r->a[4] + 0x64u, 0u);                                    /* 0x021F62 */
    wr8(m, r->a[4] + 0x68u, 0u);                                     /* 0x021F66 */
    wr16(m, r->a[4] + 0x4Au, 0xC0u);                                 /* 0x021F6A */
    wr16(m, r->a[4] + 0x48u, 0x2C84u);                               /* 0x021F70 */
    wr32(m, r->a[4], 0x21F7Cu);                                      /* 0x021F76 */
    return sub_021F7C(m, r);
}

/* ROM 0x021F7C: Scroll layer handler. */
static int sub_021F7C(const f3mem_t *m, f3regs_t *r)
{
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) >= (int32_t)0x178000u)   /* 0x021F7C..0x021F84 */
        goto L_021FAE;
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) < (int32_t)0x176980u)    /* 0x021F86..0x021F8E */
        goto L_021FA6;
    if ((int8_t)rd8(m, r->a[4] + 0x68u) < 0)                         /* 0x021F90..0x021F94 */
        goto L_021FA6;
    push_word(m, r, 0x5Bu);                                          /* 0x021F96 */
    push_long(m, r, 0x021FA0u);                                      /* 0x021F9A jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                   /* 0x021FA0 */
    wr8(m, r->a[4] + 0x68u, 0xFFu);                                  /* 0x021FA2 */

L_021FA6:
    r->a[2] = r->a[5] - 0x7F1Cu;                                     /* 0x021FA6 */
    return sub_02190E(m, r);                                          /* 0x021FAA */

L_021FAE:
    wr8(m, r->a[4] + 0x68u, 0u);                                     /* 0x021FAE */
    wr32(m, r->a[4], 0x21FB8u);                                      /* 0x021FB2 */
    return sub_021FB8(m, r);
}

/* ROM 0x021FB8: Scroll layer handler. */
static int sub_021FB8(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[4] + 0x64u);                              /* 0x021FB8 */
    if ((int32_t)rd32(m, r->a[4] + 0x44u) >= (int32_t)0x6F000u)      /* 0x021FBC..0x021FC4 */
        goto L_021FE0;
    r->d[0] += 4u;                                                   /* 0x021FC6 */
    if ((int32_t)r->d[0] <= (int32_t)0x100u)                         /* 0x021FC8..0x021FCE */
        goto L_021FEC;
    r->d[0] = 0x100u;                                                /* 0x021FD0 */
    wr32(m, r->a[4] + 0x64u, r->d[0]);                               /* 0x021FD6 */
    wr32(m, r->a[4] + 0x44u, rd32(m, r->a[4] + 0x44u) + r->d[0]);    /* 0x021FDA */
    goto L_02202E;                                                   /* 0x021FDE */

L_021FE0:
    r->d[0] -= 8u;                                                   /* 0x021FE0 */
    if ((int32_t)r->d[0] >= (int32_t)0x40u)                          /* 0x021FE2..0x021FE8 */
        goto L_021FEC;
    r->d[0] = 0x40u;                                                 /* 0x021FEA */

L_021FEC:
    wr32(m, r->a[4] + 0x64u, r->d[0]);                               /* 0x021FEC */
    wr32(m, r->a[4] + 0x44u, rd32(m, r->a[4] + 0x44u) + r->d[0]);    /* 0x021FF0 */
    if ((int32_t)rd32(m, r->a[4] + 0x44u) <= (int32_t)0x70000u)      /* 0x021FF4..0x021FFC */
        goto L_02202E;
    if ((int8_t)rd8(m, r->a[4] + 0x68u) < 0)                         /* 0x021FFE..0x022002 */
        goto L_02201A;
    push_long(m, r, 0x22066u);                                       /* 0x022004 */
    push_word(m, r, 1u);                                             /* 0x02200A */
    push_long(m, r, 0x022014u);                                      /* 0x02200E jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x022014 */
    wr8(m, r->a[4] + 0x68u, 0xFFu);                                  /* 0x022016 */

L_02201A:
    wr32(m, r->a[4] + 0x44u, 0x70000u);                              /* 0x02201A */
    wr32(m, r->a[4] + 0x64u, 0u);                                    /* 0x022022 */
    r->d[0] = 0u;                                                    /* 0x022026 */
    wr16(m, r->a[5] + 0x42u, rd16(m, r->a[5] - 0x46E2u));            /* 0x022028 */

L_02202E:
    wr32(m, r->a[4] + 0x60u, r->d[0]);                               /* 0x02202E */
    r->d[0] = r->d[0] << 6u;                                         /* 0x022032 */
    wr32(m, r->a[4] + 0x40u, rd32(m, r->a[4] + 0x40u) - r->d[0]);    /* 0x022034 */
    r->a[2] = r->a[5] - 0x7F1Cu;                                     /* 0x022038 */
    return sub_02190E(m, r);                                          /* 0x02203C */
}

/* ROM 0x022090: Scroll layer handler. */
static int sub_022090(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[5] - 0x40E4u);                            /* 0x022090 */
    r->d[0] &= 0xFFFFu;                                              /* 0x022094 */
    wr32(m, r->a[4] + 0x40u, r->d[0]);                               /* 0x02209A */
    wr32(m, r->a[4] + 0x44u, 0x70000u);                              /* 0x02209E */
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x0220A6 */
    r->d[0] = 0x30000u;                                              /* 0x0220AC */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x0220B2 */
    r->a[0] = 0x220E4u;                                              /* 0x0220B6 */
    push_long(m, r, 0x0220C0u);                                      /* 0x0220BA jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x0220C0 */
    push_long(m, r, 0x0220CAu);                                      /* 0x0220C4 jsr $13000.l */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x4Au, 0xC0u);                                 /* 0x0220CA */
    wr16(m, r->a[4] + 0x48u, 0x2C04u);                               /* 0x0220D0 */
    wr32(m, r->a[4], 0x220DCu);                                      /* 0x0220D6 */
    return sub_0220DC(m, r);
}

/* ROM 0x0220DC: Scroll layer handler. */
static int sub_0220DC(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = r->a[5] - 0x7F1Eu;                                     /* 0x0220DC */
    return sub_02190E(m, r);                                          /* 0x0220E0 */
}

/* ROM 0x02218C: Scroll layer handler. */
static int sub_02218C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[5] - 0x46E4u))); /* 0x02218C */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x30u));        /* 0x022190 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3Fu));        /* 0x022194 */
    wr16(m, r->a[4] + 0x40u, r->d[0]);                               /* 0x022198 */
    wr16(m, r->a[4] + 0x42u, 0u);                                    /* 0x02219C */
    wr32(m, r->a[4] + 0x44u, 0x80000u);                              /* 0x0221A0 */
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x0221A8 */
    r->d[0] = 0x30000u;                                              /* 0x0221AE */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x0221B4 */
    r->a[0] = 0x221E6u;                                              /* 0x0221B8 */
    push_long(m, r, 0x0221C2u);                                      /* 0x0221BC jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x0221C2 */
    push_long(m, r, 0x0221CCu);                                      /* 0x0221C6 jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x4Au, 0xC0u);                                 /* 0x0221CC */
    wr16(m, r->a[4] + 0x48u, 0x2D04u);                               /* 0x0221D2 */
    wr32(m, r->a[4], 0x221DEu);                                      /* 0x0221D8 */
    return sub_0221DE(m, r);
}

/* ROM 0x0221DE: Scroll layer handler. */
static int sub_0221DE(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = r->a[5] - 0x7F18u;                                     /* 0x0221DE */
    return sub_02190E(m, r);                                          /* 0x0221E2 */
}

/* ROM 0x0222DE: Scroll layer handler. */
static int sub_0222DE(const f3mem_t *m, f3regs_t *r)
{
    r->a[3] = 0x612000u;                                             /* 0x0222DE */
    r->a[2] = 0x222D6u;                                              /* 0x0222E4 */
    push_long(m, r, 0x0222EEu);                                      /* 0x0222E8 jsr $13090.l */
    if (Gl_013090(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[5] - 0x44E4u);                            /* 0x0222EE */
    r->d[0] &= 0xFFFFu;                                              /* 0x0222F2 */
    wr32(m, r->a[4] + 0x40u, r->d[0]);                               /* 0x0222F8 */
    wr32(m, r->a[4] + 0x44u, 0x80000u);                              /* 0x0222FC */
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x022304 */
    r->d[0] = 0x30000u;                                              /* 0x02230A */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));                /* 0x022310 */
    r->a[0] = 0x223AAu;                                              /* 0x022314 */
    push_long(m, r, 0x02231Eu);                                      /* 0x022318 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x02231E */
    push_long(m, r, 0x022328u);                                      /* 0x022322 jsr $13024.l */
    if (Gl_013024(m, r) < 0)
        return -1;
    wr32(m, r->a[4] + 0x60u, 0u);                                    /* 0x022328 */
    wr16(m, r->a[4] + 0x4Au, 0xC0u);                                 /* 0x02232C */
    wr16(m, r->a[4] + 0x48u, 0x2C84u);                               /* 0x022332 */
    wr32(m, r->a[4], 0x2233Eu);                                      /* 0x022338 */
    return sub_02233E(m, r);
}

/* ROM 0x02233E: Scroll layer handler. */
static int sub_02233E(const f3mem_t *m, f3regs_t *r)
{
    if ((int32_t)rd32(m, r->a[5] - 0x2964u) >= (int32_t)0x230000u)   /* 0x02233E..0x022346 */
        goto L_022350;
    r->a[2] = r->a[5] - 0x7F1Cu;                                     /* 0x022348 */
    return sub_02190E(m, r);                                          /* 0x02234C */

L_022350:
    push_word(m, r, 0x49u);                                          /* 0x022350 */
    push_long(m, r, 0x02235Au);                                      /* 0x022354 jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                   /* 0x02235A */
    wr8(m, r->a[4] + 0x70u, 0u);                                     /* 0x02235C */
    wr32(m, r->a[4], 0x22366u);                                      /* 0x022360 */
    return sub_022366(m, r);
}

/* ROM 0x022366: Scroll layer handler. */
static int sub_022366(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[4] + 0x60u);                              /* 0x022366 */
    r->d[0] += 3u;                                                   /* 0x02236A */
    r->d[1] = 0x400u;                                                /* 0x02236C */
    if ((int32_t)r->d[0] <= (int32_t)r->d[1])                        /* 0x022372..0x022374 */
        goto L_022378;
    r->d[0] = r->d[1];                                               /* 0x022376 */

L_022378:
    wr32(m, r->a[4] + 0x60u, r->d[0]);                               /* 0x022378 */
    r->d[0] = r->d[0] << 6u;                                         /* 0x02237C */
    wr32(m, r->a[4] + 0x40u, rd32(m, r->a[4] + 0x40u) - r->d[0]);    /* 0x02237E */
    if ((int32_t)rd32(m, r->a[4] + 0x10u) > (int32_t)0x4000u)        /* 0x022382..0x02238A */
        goto L_0223A2;
    if ((int8_t)rd8(m, r->a[4] + 0x70u) < 0)                         /* 0x02238C..0x022390 */
        goto L_0223A2;
    push_word(m, r, 0x49u);                                          /* 0x022392 */
    push_long(m, r, 0x02239Cu);                                      /* 0x022396 jsr $b57d2.l */
    if (Gl_0B57D2(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                   /* 0x02239C */
    wr8(m, r->a[4] + 0x70u, 0xFFu);                                  /* 0x02239E */

L_0223A2:
    r->a[2] = r->a[5] - 0x7F1Cu;                                     /* 0x0223A2 */
    return sub_02190E(m, r);                                          /* 0x0223A6 */
}

/* ROM 0x0223D0: Scroll layer handler. */
static int sub_0223D0(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x203u);                                /* 0x0223D0 */
    r->d[0] = 0x8000u;                                               /* 0x0223D6 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x5556u));                /* 0x0223DC */
    r->a[0] = 0x2244Cu;                                              /* 0x0223E0 */
    push_long(m, r, 0x0223EAu);                                      /* 0x0223E4 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x0223EA */
    push_long(m, r, 0x0223F4u);                                      /* 0x0223EE jsr $13000.l */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x223FAu);                                      /* 0x0223F4 */
    return sub_0223FA(m, r);
}

/* ROM 0x0223FA: Scroll layer handler. */
static int sub_0223FA(const f3mem_t *m, f3regs_t *r)
{
    if ((int32_t)rd32(m, r->a[4] + 0x10u) <= (int32_t)0xFFFF8000u)   /* 0x0223FA..0x022402 */
        goto L_022410;
    push_long(m, r, 0x02240Au);                                      /* 0x022404 jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    return sub_01310A(m, r);                                         /* 0x02240A */

L_022410:
    wr8(m, r->a[4] + 0x30u, 0u);                                     /* 0x022410 */
    push_long(m, r, 0x2242Eu);                                       /* 0x022414 */
    push_word(m, r, 1u);                                             /* 0x02241A */
    push_long(m, r, 0x022424u);                                      /* 0x02241E jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x022424 */
    wr32(m, r->a[4], 0x2242Cu);                                      /* 0x022426 */
    return sub_02242C(m, r);
}

/* ROM 0x02242C: Scroll layer handler. */
static int sub_02242C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                   /* 0x02242C */
    return 0;
}

/* ROM 0x02361C: Apply the camera offset to the final layer. */
static int sub_02361C(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[5] - 0x7F40u, rd32(m, r->a[5] - 0x40E8u));          /* 0x02361C */
    r->d[0] = rd32(m, r->a[5] - 0x2968u);                            /* 0x023622 */
    r->d[0] = r->d[0] << 4u;                                         /* 0x023626 */
    r->d[0] += 0x900000u;                                            /* 0x023628 */
    wr32(m, r->a[5] - 0x40E8u, r->d[0]);                             /* 0x02362E */
    r->a[7] += 4u;                                                   /* 0x023632 */
    return 0;
}

/* ROM 0x023E3C: Create the ten objects described by the coordinate table. */
static int sub_023E3C(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = 0x23E60u;                                              /* 0x023E3C */

L_023E40:
    r->d[0] = 0u;                                                    /* 0x023E40 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, r->a[2])));       /* 0x023E42 */
    r->a[2] += 2u;
    r->d[1] = (uint32_t)(int16_t)r->d[1];                            /* 0x023E44 */
    r->d[1] = r->d[1] << 8u;                                         /* 0x023E46 */
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, r->a[2])));       /* 0x023E48 */
    r->a[2] += 2u;
    r->d[2] = (uint32_t)(int16_t)r->d[2];                            /* 0x023E4A */
    r->d[2] = r->d[2] << 8u;                                         /* 0x023E4C */
    r->d[3] = 0xBu;                                                  /* 0x023E4E */
    push_long(m, r, 0x023E56u);                                      /* 0x023E50 jsr $3a590.l */
    if (Gl_03A590(m, r) < 0)
        return -1;
    if (r->a[2] < 0x23E88u)                                          /* 0x023E56..0x023E5C */
        goto L_023E40;
    r->a[7] += 4u;                                                   /* 0x023E5E */
    return 0;
}

/* ROM 0x023E88: Scroll layer handler. */
static int sub_023E88(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x023E8Cu);                                      /* 0x023E88 jsr $286c.w */
    if (Gl_00286C(m, r) < 0)
        return -1;
    push_long(m, r, 0x023E92u);                                      /* 0x023E8C jsr $13048.l */
    if (Gl_013048(m, r) < 0)
        return -1;
    push_long(m, r, 0x023E98u);                                      /* 0x023E92 jsr $9dfc.l */
    if (Gl_009DFC(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x23EA0u);                                      /* 0x023E98 */
    r->a[7] += 4u;                                                   /* 0x023E9E */
    return 0;
}

/* ROM 0x023EA0: Scroll layer handler. */
static int sub_023EA0(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] - 0x5CCCu, 0xBu);                                 /* 0x023EA0 */
    wr8(m, r->a[5] - 0x5CCAu, 0xBu);                                 /* 0x023EA6 */
    wr8(m, r->a[5] - 0x5CC8u, 0xBu);                                 /* 0x023EAC */
    wr32(m, r->a[4], 0x23EBAu);                                      /* 0x023EB2 */
    r->a[7] += 4u;                                                   /* 0x023EB8 */
    return 0;
}

/* ROM 0x023EBA: Scroll layer handler. */
static int sub_023EBA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[4]);                                        /* 0x023EBA */
    r->d[0] = 0u;                                                    /* 0x023EBC */
    r->d[1] = 0u;                                                    /* 0x023EBE */
    r->d[2] = 0x2000000u;                                            /* 0x023EC0 */
    r->d[3] = 0xFFFE6667u;                                           /* 0x023EC6 */
    r->d[4] = 0xB800B8u;                                             /* 0x023ECC */
    r->d[5] = set_word(r->d[5], (uint16_t)(0x60u));                  /* 0x023ED2 */
    r->d[6] = 1u;                                                    /* 0x023ED6 */
    r->d[7] = 0x140u;                                                /* 0x023ED8 */
    r->a[1] = 0x4028C0u;                                             /* 0x023EDE */
    push_long(m, r, 0x023EEAu);                                      /* 0x023EE4 jsr $dd66.l */
    if (sub_00DD66(m, r) < 0)
        return -1;
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x023EEA */
    r->a[7] += 4u;
    wr32(m, r->a[4], 0x23EF4u);                                      /* 0x023EEC */
    r->a[7] += 4u;                                                   /* 0x023EF2 */
    return 0;
}

/* ROM 0x023EF4: Scroll layer handler. */
static int sub_023EF4(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] - 0x5CD0u, 0xFFu);                                /* 0x023EF4 */
    push_long(m, r, 0x023EFCu);                                      /* 0x023EF8 jsr $283c.w */
    if (Gl_00283C(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x16u, 0x102u);                                /* 0x023EFC */
    r->d[0] = 0x10000u;                                              /* 0x023F02 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x8000u));                /* 0x023F08 */
    r->a[0] = 0x240A4u;                                              /* 0x023F0C */
    push_long(m, r, 0x023F16u);                                      /* 0x023F10 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0u);                                     /* 0x023F16 */
    wr32(m, r->a[4] + 0x44u, 0x23FC8u);                              /* 0x023F1A */
    wr16(m, r->a[4] + 0x48u, 0u);                                    /* 0x023F22 */
    wr32(m, r->a[4], 0x23F2Cu);                                      /* 0x023F26 */
    return sub_023F2C(m, r);
}

/* ROM 0x023F2C: Scroll layer handler. */
static int sub_023F2C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[4]);                                        /* 0x023F2C */
    r->a[4] = 0x4028C0u;                                             /* 0x023F2E */
    push_long(m, r, 0x023F3Au);                                      /* 0x023F34 jsr $e2a8.l */
    if (Gl_00E2A8(m, r) < 0)
        return -1;
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x023F3A */
    r->a[7] += 4u;
    wr32(m, r->a[5] - 0x7F44u, rd32(m, r->a[4] + 0x38u));            /* 0x023F3C */
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x023F42 */
    r->d[0] = r->d[0] << 7u;                                         /* 0x023F46 */
    r->d[1] = rd32(m, r->a[4] + 0x38u);                              /* 0x023F48 */
    r->d[1] += r->d[0];                                              /* 0x023F4C */
    wr32(m, r->a[4] + 0x38u, r->d[1]);                               /* 0x023F4E */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                     /* 0x023F52 */
    wr16(m, r->a[4] + 0x34u, r->d[1]);                               /* 0x023F54 */
    wr16(m, r->a[4] + 0x18u, r->d[1]);                               /* 0x023F58 */
    push_long(m, r, 0x023F62u);                                      /* 0x023F5C jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    if (rd32(m, r->a[4] + 0x1Cu) != 0x2415Eu)                        /* 0x023F62..0x023F6A */
        goto L_023F8E;
    if (rd32(m, r->a[5] - 0x2954u) != 0x1800u)                       /* 0x023F6C..0x023F74 */
        goto L_023F86;
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE2u) != 0u)                  /* 0x023F76..0x023F7A */
        goto L_023F86;
    wr32(m, r->a[4] + 0x1Cu, 0x24164u);                              /* 0x023F7C */
    goto L_023F8E;                                                   /* 0x023F84 */

L_023F86:
    wr32(m, r->a[4] + 0x1Cu, 0x240E6u);                              /* 0x023F86 */

L_023F8E:
    if (rd32(m, r->a[4] + 0x1Cu) == 0x24290u)                        /* 0x023F8E..0x023F96 */
        goto L_024048;
    wr16(m, r->a[4] + 0x48u, rd16(m, r->a[4] + 0x48u) + 1u);         /* 0x023F9A */
    wr16(m, r->a[4] + 0x48u, rd16(m, r->a[4] + 0x48u) & 3u);         /* 0x023F9E */
    if ((uint16_t)rd16(m, r->a[4] + 0x48u) != 0u)                    /* 0x023FA4 */
        goto L_023FC6;
    r->a[0] = rd32(m, r->a[4] + 0x44u);                              /* 0x023FA6 */
    r->a[0] += 8u;                                                   /* 0x023FAA */
    if (r->a[0] < 0x24048u)                                          /* 0x023FAC..0x023FB2 */
        goto L_023FB8;
    r->a[0] = 0x23FC8u;                                              /* 0x023FB4 */

L_023FB8:
    wr32(m, r->a[4] + 0x44u, r->a[0]);                               /* 0x023FB8 */
    r->d[1] = 3u;                                                    /* 0x023FBC */
    r->d[0] = set_word(r->d[0], (uint16_t)(0x212Cu));                /* 0x023FBE */
    push_long(m, r, 0x023FC6u);                                      /* 0x023FC2 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;

L_023FC6:
    r->a[7] += 4u;                                                   /* 0x023FC6 */
    return 0;

L_024048:
    push_long(m, r, 0x02404Cu);                                      /* 0x024048 jsr $286c.w */
    if (Gl_00286C(m, r) < 0)
        return -1;
    wr8(m, r->a[5] - 0x5CCCu, 0xFu);                                 /* 0x02404C */
    wr8(m, r->a[5] - 0x5CCAu, 0xFu);                                 /* 0x024052 */
    wr8(m, r->a[5] - 0x5CC8u, 0xFu);                                 /* 0x024058 */
    wr8(m, r->a[5] - 0x5CD0u, 0u);                                   /* 0x02405E */
    wr32(m, r->a[4], 0x2406Au);                                      /* 0x024062 */
    r->a[7] += 4u;                                                   /* 0x024068 */
    return 0;
}

/* ROM 0x02406A: Scroll layer handler. */
static int sub_02406A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x24084u);                                       /* 0x02406A */
    push_word(m, r, 1u);                                             /* 0x024070 */
    push_long(m, r, 0x02407Au);                                      /* 0x024074 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x02407A */
    wr32(m, r->a[4], 0x24082u);                                      /* 0x02407C */
    return sub_024082(m, r);
}

/* ROM 0x024082: Scroll layer handler. */
static int sub_024082(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                   /* 0x024082 */
    return 0;
}

/* ROM 0x024292: Scroll layer handler. */
static int sub_024292(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x108u);                                /* 0x024292 */
    r->d[0] = 0x70000u;                                              /* 0x024298 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xE000u));                /* 0x02429E */
    r->a[0] = 0x242E4u;                                              /* 0x0242A2 */
    push_long(m, r, 0x0242ACu);                                      /* 0x0242A6 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0u);                                     /* 0x0242AC */
    push_long(m, r, 0x0242B6u);                                      /* 0x0242B0 jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x242BCu);                                      /* 0x0242B6 */
    return sub_0242BC(m, r);
}

/* ROM 0x0242BC: Scroll layer handler. */
static int sub_0242BC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0242C2u);                                      /* 0x0242BC jsr $12c04.l */
    if (Gl_012C04(m, r) < 0)
        return -1;
    r->d[1] = rd32(m, r->a[4] + 0x38u);                              /* 0x0242C2 */
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x0242C6 */
    r->d[0] = r->d[0] << 5u;                                         /* 0x0242CA */
    r->d[1] += r->d[0];                                              /* 0x0242CC */
    wr32(m, r->a[4] + 0x38u, r->d[1]);                               /* 0x0242CE */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                     /* 0x0242D2 */
    wr16(m, r->a[4] + 0x34u, r->d[1]);                               /* 0x0242D4 */
    wr16(m, r->a[4] + 0x18u, r->d[1]);                               /* 0x0242D8 */
    push_long(m, r, 0x0242E2u);                                      /* 0x0242DC jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x0242E2 */
    return 0;
}

/* ROM 0x024372: Scroll layer handler. */
static int sub_024372(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 8u, 0u);                                       /* 0x024372 */
    wr32(m, r->a[4] + 0xCu, 0u);                                     /* 0x024376 */
    wr32(m, r->a[4] + 0x10u, 0x30000u);                              /* 0x02437A */
    wr16(m, r->a[4] + 0x28u, 0x400u);                                /* 0x024382 */
    wr16(m, r->a[4] + 0x14u, 0xC000u);                               /* 0x024388 */
    wr16(m, r->a[4] + 0x16u, 0x104u);                                /* 0x02438E */
    wr8(m, r->a[4] + 0x30u, 0u);                                     /* 0x024394 */
    r->d[0] = 0xFE600000u;                                           /* 0x024398 */
    wr32(m, r->a[4] + 0x38u, r->d[0]);                               /* 0x02439E */
    wr32(m, r->a[5] - 0x7F4Cu, r->d[0]);                             /* 0x0243A2 */
    wr32(m, r->a[4], 0x243ACu);                                      /* 0x0243A6 */
    return sub_0243AC(m, r);
}

/* ROM 0x0243AC: Scroll layer handler. */
static int sub_0243AC(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[4] + 0x38u) >= (int16_t)0x40u)         /* 0x0243AC..0x0243B2 */
        goto L_0243C6;
    push_long(m, r, 0x0243BAu);                                      /* 0x0243B4 jsr $12c04.l */
    if (Gl_012C04(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x0243BA */
    r->d[0] = r->d[0] << 6u;                                         /* 0x0243BE */
    wr32(m, r->a[4] + 0x38u, rd32(m, r->a[4] + 0x38u) + r->d[0]);    /* 0x0243C0 */
    r->a[7] += 4u;                                                   /* 0x0243C4 */
    return 0;

L_0243C6:
    push_long(m, r, 0x243E0u);                                       /* 0x0243C6 */
    push_word(m, r, 1u);                                             /* 0x0243CC */
    push_long(m, r, 0x0243D6u);                                      /* 0x0243D0 jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0243D6 */
    wr32(m, r->a[4], 0x243DEu);                                      /* 0x0243D8 */
    return sub_0243DE(m, r);
}

/* ROM 0x0243DE: Scroll layer handler. */
static int sub_0243DE(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                   /* 0x0243DE */
    return 0;
}

/* ROM 0x024404: Scroll layer handler. */
static int sub_024404(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 8u, 0u);                                       /* 0x024404 */
    wr32(m, r->a[4] + 0xCu, 0u);                                     /* 0x024408 */
    wr32(m, r->a[4] + 0x10u, 0x50000u);                              /* 0x02440C */
    wr16(m, r->a[4] + 0x28u, 0x600u);                                /* 0x024414 */
    wr16(m, r->a[4] + 0x14u, 0xD556u);                               /* 0x02441A */
    wr16(m, r->a[4] + 0x16u, 0x106u);                                /* 0x024420 */
    wr8(m, r->a[4] + 0x30u, 0u);                                     /* 0x024426 */
    r->d[0] = 0xFEE40000u;                                           /* 0x02442A */
    wr32(m, r->a[4] + 0x38u, r->d[0]);                               /* 0x024430 */
    wr32(m, r->a[5] - 0x7F54u, r->d[0]);                             /* 0x024434 */
    wr32(m, r->a[4], 0x2443Eu);                                      /* 0x024438 */
    return sub_02443E(m, r);
}

/* ROM 0x02443E: Scroll layer handler. */
static int sub_02443E(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[4] + 0x38u) >= (int16_t)0x40u)         /* 0x02443E..0x024444 */
        goto L_024460;
    push_long(m, r, 0x02444Cu);                                      /* 0x024446 jsr $12c04.l */
    if (Gl_012C04(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x02444C */
    r->d[0] = r->d[0] << 8u;                                         /* 0x024450 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] / (int32_t)6u);            /* 0x024452 */
    wr32(m, r->a[4] + 0x38u, rd32(m, r->a[4] + 0x38u) + r->d[0]);    /* 0x02445A */
    r->a[7] += 4u;                                                   /* 0x02445E */
    return 0;

L_024460:
    push_long(m, r, 0x2447Au);                                       /* 0x024460 */
    push_word(m, r, 1u);                                             /* 0x024466 */
    push_long(m, r, 0x024470u);                                      /* 0x02446A jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x024470 */
    wr32(m, r->a[4], 0x24478u);                                      /* 0x024472 */
    return sub_024478(m, r);
}

/* ROM 0x024478: Scroll layer handler. */
static int sub_024478(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                   /* 0x024478 */
    return 0;
}

/* ROM 0x02449E: Scroll layer handler. */
static int sub_02449E(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x10u, 0xF0000u);                              /* 0x02449E */
    wr16(m, r->a[4] + 0x28u, 0x1000u);                               /* 0x0244A6 */
    wr16(m, r->a[4] + 0x14u, 0xF000u);                               /* 0x0244AC */
    wr16(m, r->a[4] + 0x16u, 0x110u);                                /* 0x0244B2 */
    wr8(m, r->a[4] + 0x30u, 0u);                                     /* 0x0244B8 */
    push_long(m, r, 0x0244C2u);                                      /* 0x0244BC jsr $1306c.l */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x244C8u);                                      /* 0x0244C2 */
    return sub_0244C8(m, r);
}

/* ROM 0x0244C8: Scroll layer handler. */
static int sub_0244C8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0244CEu);                                      /* 0x0244C8 jsr $12c04.l */
    if (Gl_012C04(m, r) < 0)
        return -1;
    r->d[1] = rd32(m, r->a[4] + 0x38u);                              /* 0x0244CE */
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x0244D2 */
    r->d[0] = r->d[0] << 4u;                                         /* 0x0244D6 */
    r->d[1] += r->d[0];                                              /* 0x0244D8 */
    wr32(m, r->a[4] + 0x38u, r->d[1]);                               /* 0x0244DA */
    r->a[7] += 4u;                                                   /* 0x0244DE */
    return 0;
}

/* ROM 0x0244E0: Scroll layer handler. */
static int sub_0244E0(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x108u);                                /* 0x0244E0 */
    r->d[0] = 0x70000u;                                              /* 0x0244E6 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xE000u));                /* 0x0244EC */
    r->a[0] = 0x2463Eu;                                              /* 0x0244F0 */
    push_long(m, r, 0x0244FAu);                                      /* 0x0244F4 jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0u);                                     /* 0x0244FA */
    push_long(m, r, 0x024504u);                                      /* 0x0244FE jsr $13024.l */
    if (Gl_013024(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[5] - 0x40ECu);                            /* 0x024504 */
    r->d[0] &= 0xFFFFu;                                              /* 0x024508 */
    wr32(m, r->a[4] + 0x38u, r->d[0]);                               /* 0x02450E */
    wr32(m, r->a[4], 0x24518u);                                      /* 0x024512 */
    return sub_024518(m, r);
}

/* ROM 0x024518: Scroll layer handler. */
static int sub_024518(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x10u, 0x70000u);                              /* 0x024518 */
    wr16(m, r->a[4] + 0x28u, 0x800u);                                /* 0x024520 */
    if (rd32(m, r->a[4] + 0x1Cu) == 0x246EEu)                        /* 0x024526..0x02452E */
        goto L_02457A;
    push_long(m, r, 0x024536u);                                      /* 0x024530 jsr $12c04.l */
    if (Gl_012C04(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F4Cu, rd16(m, r->a[5] - 0x7F4Cu) - 0x10u);  /* 0x024536 */
    r->d[1] = rd32(m, r->a[4] + 0x38u);                              /* 0x02453C */
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                            /* 0x024540 */
    r->d[0] = r->d[0] << 5u;                                         /* 0x024544 */
    r->d[1] += r->d[0];                                              /* 0x024546 */
    wr32(m, r->a[4] + 0x38u, r->d[1]);                               /* 0x024548 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                     /* 0x02454C */
    wr16(m, r->a[4] + 0x34u, r->d[1]);                               /* 0x02454E */
    wr16(m, r->a[4] + 0x18u, r->d[1]);                               /* 0x024552 */
    push_long(m, r, 0x02455Cu);                                      /* 0x024556 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    if (rd32(m, r->a[4] + 0x1Cu) < 0x246A6u)                         /* 0x02455C..0x024564 */
        goto L_024578;
    wr32(m, r->a[4] + 0x10u, 0x4000u);                               /* 0x024566 */
    wr16(m, r->a[4] + 0x28u, 0x140u);                                /* 0x02456E */
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x024574 */

L_024578:
    r->a[7] += 4u;                                                   /* 0x024578 */
    return 0;

L_02457A:
    wr16(m, r->a[4] + 0x16u, 0x405u);                                /* 0x02457A */
    r->d[0] = 0x4000u;                                               /* 0x024580 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x3334u));                /* 0x024586 */
    r->a[0] = 0x247C6u;                                              /* 0x02458A */
    push_long(m, r, 0x024594u);                                      /* 0x02458E jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x024594 */
    wr32(m, r->a[4] + 0x40u, 0x246F8u);                              /* 0x024598 */
    wr32(m, r->a[4] + 0x44u, 0xC800u);                               /* 0x0245A0 */
    wr32(m, r->a[4] + 0x48u, 0xF000u);                               /* 0x0245A8 */
    wr16(m, r->a[4] + 0x38u, 0xFFF8u);                               /* 0x0245B0 */
    wr16(m, r->a[4] + 0x3Au, 0u);                                    /* 0x0245B6 */
    wr32(m, r->a[4], 0x245C0u);                                      /* 0x0245BA */
    return sub_0245C0(m, r);
}

/* ROM 0x0245C0: Scroll layer handler. */
static int sub_0245C0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0245C6u);                                      /* 0x0245C0 jsr $12d4c.l */
    if (Gl_012D4C(m, r) < 0)
        return -1;
    push_long(m, r, 0x0245CCu);                                      /* 0x0245C6 jsr $1310a.l */
    if (sub_01310A(m, r) < 0)
        return -1;
    if (rd32(m, rd32(m, r->a[4] + 0x1Cu) + 4u) != 0xD49A8u)          /* 0x0245CC..0x0245D8 */
        goto L_02463C;
    r->a[0] = rd32(m, r->a[4] + 0x40u);                              /* 0x0245DA */
    r->d[6] = 0u;                                                    /* 0x0245DE */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));  /* 0x0245E0 */
    r->a[0] += 1u;
    wr32(m, r->a[4] + 0x40u, r->a[0]);                               /* 0x0245E2 */
    r->d[1] = rd32(m, r->a[4] + 0x48u);                              /* 0x0245E6 */
    r->d[1] += 0x5000u;                                              /* 0x0245EA */
    wr32(m, r->a[4] + 0x48u, r->d[1]);                               /* 0x0245F0 */
    if ((int8_t)r->d[6] >= 0)                                        /* 0x0245F4..0x0245F6 */
        goto L_02460E;
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] & 0x7Fu));        /* 0x0245F8 */
    r->d[0] = 0u;                                                    /* 0x0245FC */
    r->d[2] = 0x6000u;                                               /* 0x0245FE */
    r->d[3] = 0xCu;                                                  /* 0x024604 */
    r->d[4] = 1u;                                                    /* 0x024606 */
    push_long(m, r, 0x02460Eu);                                      /* 0x024608 jsr $3a590.l */
    if (Gl_03A590(m, r) < 0)
        return -1;

L_02460E:
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + r->d[6]));      /* 0x02460E */
    r->a[0] = 0x2476Cu + (uint32_t)(int16_t)r->d[6] * 4u;            /* 0x024610 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[0]));                      /* 0x024616 */
    r->a[0] += 4u;
    r->d[1] = rd32(m, r->a[4] + 0x44u);                              /* 0x02461A */
    r->d[1] += 0x5000u;                                              /* 0x02461E */
    wr32(m, r->a[4] + 0x44u, r->d[1]);                               /* 0x024624 */
    r->d[4] = rd32(m, r->a[0]);                                      /* 0x024628 */
    r->a[0] += 4u;
    if ((int32_t)r->d[4] < 0)                                        /* 0x02462A */
        goto L_02463C;
    r->d[0] = 0u;                                                    /* 0x02462C */
    r->d[2] = 0x4000u;                                               /* 0x02462E */
    r->d[3] = 0xEu;                                                  /* 0x024634 */
    push_long(m, r, 0x02463Cu);                                      /* 0x024636 jsr $3a4a4.l */
    if (Gl_03A4A4(m, r) < 0)
        return -1;

L_02463C:
    r->a[7] += 4u;                                                   /* 0x02463C */
    return 0;
}

/* ROM 0x024826: Scroll layer handler. */
static int sub_024826(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x203u);                                /* 0x024826 */
    r->d[0] = 0x8000u;                                               /* 0x02482C */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x5556u));                /* 0x024832 */
    r->a[0] = 0x24958u;                                              /* 0x024836 */
    push_long(m, r, 0x024840u);                                      /* 0x02483A jsr $13250.l */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                                  /* 0x024840 */
    push_long(m, r, 0x02484Au);                                      /* 0x024844 jsr $13000.l */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr32(m, r->a[4] + 0x40u, 0x248CEu);                              /* 0x02484A */
    wr32(m, r->a[4] + 0x44u, 0xF000u);                               /* 0x024852 */
    wr32(m, r->a[4], 0x24860u);                                      /* 0x02485A */
    return Gl_024860(m, r);
}

/* ROM 0x09F25C: Clear six longs of stage state. */
static int sub_09F25C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                                    /* 0x09F25C */
    r->a[0] = r->a[5] + 0x6928u;                                     /* 0x09F25E */
    r->d[1] = 5u;                                                    /* 0x09F262 */

L_09F264:
    wr32(m, r->a[0], r->d[0]);                                       /* 0x09F264 */
    r->a[0] += 4u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x09F266 */
    if ((uint16_t)r->d[1] != 0xFFFFu)
        goto L_09F264;
    r->a[7] += 4u;                                                   /* 0x09F26A */
    return 0;
}

/* ROM 0x0B55EA: Flush one queued packet. */
static int sub_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = r->a[5] + 0x7122u;                                     /* 0x0B55EA */
    r->d[0] = 0u;                                                    /* 0x0B55EE */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[2]));  /* 0x0B55F0 */
    r->a[2] += 1u;
    wr8(m, r->a[1] + (uint32_t)(int16_t)r->d[1], r->d[0]);           /* 0x0B55F2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x0B55F6 */
    goto L_0B55FE;                                                   /* 0x0B55F8 */

L_0B55FA:
    wr8(m, r->a[1] + (uint32_t)(int16_t)r->d[1], rd8(m, r->a[2]));   /* 0x0B55FA */
    r->a[2] += 1u;

L_0B55FE:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u));           /* 0x0B55FE */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0x3FFu));       /* 0x0B5600 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x0B5604 */
    if ((uint16_t)r->d[0] != 0xFFFFu)
        goto L_0B55FA;
    r->a[7] += 4u;                                                   /* 0x0B5608 */
    return 0;
}

/* ROM 0x0B5698: Send the channel command and its volume. Bit 7 selects
 * a second volume packet, but the channel table retains the original byte. */
static int sub_0B5698(const f3mem_t *m, f3regs_t *r)
{
    uint8_t channel = rd8(m, r->a[0]);                   /* 0x0B5698..0x0B569C */
    uint8_t index = channel & 0x7Fu;                     /* 0x0B56C8 */
    wr8(m, r->a[5] + 0x70A2u + index, channel);          /* 0x0B569E..0x0B56A2, 0x0B56CC..0x0B56D0 */
    int dual = channel & 0x80u;
    if (dual)
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | index;       /* 0x0B56D4 */
    uint32_t msg = r->a[5] + 0x7122u;
    wr16(m, msg, 0x0381u);                               /* 0x0B56A6..0x0B56AA, 0x0B56D6..0x0B56DA */
    wr8(m, msg + 2u, channel);                           /* 0x0B56AE, 0x0B56DE */
    push_long(m, r, dual ? 0x0B56E4u : 0x0B56B4u);       /* 0x0B56B0, 0x0B56E0 */
    sub_0B55EA(m, r);
    for (int i = 0; i < (dual ? 2 : 1); ++i) {          /* 0x0B56B4..0x0B56C2, 0x0B56E4..0x0B5704 */
        wr16(m, msg, 0x0486u);
        wr8(m, msg + 2u, i ? index : channel);
        wr8(m, msg + 3u, rd8(m, r->a[0] + 1u));
        push_long(m, r, i ? 0x0B5708u : (dual ? 0x0B56F6u : 0x0B56C6u));
        sub_0B55EA(m, r);
    }
    r->a[7] += 4u;                                       /* 0x0B56C6, 0x0B5708 */
    return 0;
}

/* ROM 0x0B562A: Dispatch a sound command through the packet table. */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[5] - 0x5D1Cu) < 0)                       /* 0x0B562A..0x0B562E */
        goto L_0B563E;
    if ((uint8_t)rd8(m, r->a[5] - 0x5D50u) == 0u)                    /* 0x0B5630..0x0B5634 */
        goto L_0B563C;
    if ((uint8_t)rd8(m, r->a[5] - 0x5CF7u) != 0u)                    /* 0x0B5636..0x0B563A */
        goto L_0B563E;

L_0B563C:
    r->a[7] += 4u;                                                   /* 0x0B563C */
    return 0;

L_0B563E:
    if ((int8_t)rd8(m, r->a[5] - 0x7F5Cu) < 0)                       /* 0x0B563E..0x0B5642 */
        goto L_0B563C;
    push_long(m, r, r->a[2]);                                        /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    if ((uint8_t)rd8(m, r->a[5] + 0x70A0u) != 0u)                    /* 0x0B5648..0x0B564C */
        goto L_0B5688;
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[7] + 0x1Cu))); /* 0x0B564E */
    if ((int16_t)r->d[0] < 0)                                        /* 0x0B5652 */
        goto L_0B5688;
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, 0xB5EB4u)));      /* 0x0B5654 */
    if ((int16_t)r->d[0] > (int16_t)r->d[2])                         /* 0x0B565A..0x0B565C */
        goto L_0B5688;
    r->a[1] = 0xC00000u;                                             /* 0x0B565E */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, r->a[1] + 0x480u))); /* 0x0B5664 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 1u)); /* 0x0B5668 */
    r->a[0] = rd32(m, r->a[5] + 0x709Cu);                            /* 0x0B566A */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int16_t)r->d[0] * 4u);    /* 0x0B566E */
    r->d[0] = 0u;                                                    /* 0x0B5672 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));  /* 0x0B5674 */
    r->a[0] += 1u;
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, 0xB568Eu + (uint32_t)(int16_t)r->d[0] * 2u))); /* 0x0B5676 */
    /* nop */                                                        /* 0x0B567A */
    /* nop */                                                        /* 0x0B567C */
    push_long(m, r, 0x0B5682u);                                      /* 0x0B567E jsr $b568e(pc, d0.w) */
    switch ((uint16_t)r->d[0]) {
    case 0xAu: if (sub_0B5698(m, r) < 0) return -1; break;
    case 0x7Cu: if (sub_0B570A(m, r) < 0) return -1; break;
    case 0xC0u: if (sub_0B574E(m, r) < 0) return -1; break;
    case 0x12Cu: if (sub_0B57BA(m, r) < 0) return -1; break;
    case 0x142u: if (sub_0B57D0(m, r) < 0) return -1; break;
    default: return -1;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x0B5682 */
    wr16(m, r->a[1] + 0x480u, r->d[1]);                              /* 0x0B5684 */

L_0B5688:
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x0B5688 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 0xCu);
    r->a[1] = rd32(m, r->a[7] + 0x10u);
    r->a[2] = rd32(m, r->a[7] + 0x14u);
    r->a[7] += 0x18u;
    r->a[7] += 4u;                                                   /* 0x0B568C */
    return 0;
}

/* ROM 0x0B570A: Queue the three sound command packets. */
static int sub_0B570A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                                    /* 0x0B570A */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));  /* 0x0B570C */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x7Fu));        /* 0x0B570E */
    r->a[2] = r->a[5] + 0x70A2u;                                     /* 0x0B5712 */
    wr8(m, r->a[2] + (uint32_t)(int16_t)r->d[0], rd8(m, r->a[0]));   /* 0x0B5716 */
    r->a[2] = r->a[5] + 0x7122u;                                     /* 0x0B571A */
    wr16(m, r->a[2], 0x381u);                                        /* 0x0B571E */
    r->a[2] += 2u;
    wr8(m, r->a[2], rd8(m, r->a[0]));                                /* 0x0B5722 */
    r->a[2] += 1u;
    push_long(m, r, 0x0B5728u);                                      /* 0x0B5724 bsr.w $b55ea */
    if (sub_0B55EA(m, r) < 0)
        return -1;
    r->a[2] = r->a[5] + 0x7122u;                                     /* 0x0B5728 */
    wr16(m, r->a[2], 0x486u);                                        /* 0x0B572C */
    r->a[2] += 2u;
    wr8(m, r->a[2], rd8(m, r->a[0]));                                /* 0x0B5730 */
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, r->a[0] + 1u));                           /* 0x0B5732 */
    r->a[2] += 1u;
    push_long(m, r, 0x0B573Au);                                      /* 0x0B5736 bsr.w $b55ea */
    if (sub_0B55EA(m, r) < 0)
        return -1;
    r->a[2] = r->a[5] + 0x7122u;                                     /* 0x0B573A */
    wr16(m, r->a[2], 0x488u);                                        /* 0x0B573E */
    r->a[2] += 2u;
    wr8(m, r->a[2], rd8(m, r->a[0]));                                /* 0x0B5742 */
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, r->a[0] + 2u));                           /* 0x0B5744 */
    r->a[2] += 1u;
    push_long(m, r, 0x0B574Cu);                                      /* 0x0B5748 bsr.w $b55ea */
    if (sub_0B55EA(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                   /* 0x0B574C */
    return 0;
}

/* ROM 0x0B574E: Replace the selected sound channel. */
static int sub_0B574E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                                    /* 0x0B574E */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));  /* 0x0B5750 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x0B5752 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 3u));          /* 0x0B5756 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + rd8(m, r->a[0] + 2u)); /* 0x0B5758 */
    push_long(m, r, r->a[5] + 0x7075u + (uint32_t)(int16_t)r->d[0]); /* 0x0B575C */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] + 0x7075u + (uint32_t)(int16_t)r->d[0])); /* 0x0B5762 */
    if ((uint8_t)r->d[0] == 0u)                                      /* 0x0B5768 */
        goto L_0B577E;
    r->a[2] = r->a[5] + 0x7122u;                                     /* 0x0B576A */
    wr16(m, r->a[2], 0x58Fu);                                        /* 0x0B576E */
    r->a[2] += 2u;
    wr8(m, r->a[2], rd8(m, r->a[0]));                                /* 0x0B5772 */
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, r->a[0] + 2u));                           /* 0x0B5774 */
    r->a[2] += 1u;
    wr8(m, r->a[2], r->d[0]);                                        /* 0x0B5778 */
    r->a[2] += 1u;
    push_long(m, r, 0x0B577Eu);                                      /* 0x0B577A bsr.w $b55ea */
    if (sub_0B55EA(m, r) < 0)
        return -1;

L_0B577E:
    r->a[2] = r->a[5] + 0x7122u;                                     /* 0x0B577E */
    wr16(m, r->a[2], 0x68Du);                                        /* 0x0B5782 */
    r->a[2] += 2u;
    wr8(m, r->a[2], rd8(m, r->a[0]));                                /* 0x0B5786 */
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, r->a[0] + 2u));                           /* 0x0B5788 */
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, r->a[0] + 3u));                           /* 0x0B578C */
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, r->a[0] + 4u));                           /* 0x0B5790 */
    r->a[2] += 1u;
    push_long(m, r, 0x0B5798u);                                      /* 0x0B5794 bsr.w $b55ea */
    if (sub_0B55EA(m, r) < 0)
        return -1;
    r->a[2] = r->a[5] + 0x7122u;                                     /* 0x0B5798 */
    wr16(m, r->a[2], 0x68Eu);                                        /* 0x0B579C */
    r->a[2] += 2u;
    wr8(m, r->a[2], rd8(m, r->a[0]));                                /* 0x0B57A0 */
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, r->a[0] + 2u));                           /* 0x0B57A2 */
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, r->a[0] + 5u));                           /* 0x0B57A6 */
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, r->a[0] + 1u));                           /* 0x0B57AA */
    r->a[2] += 1u;
    push_long(m, r, 0x0B57B2u);                                      /* 0x0B57AE bsr.w $b55ea */
    if (sub_0B55EA(m, r) < 0)
        return -1;
    r->a[2] = rd32(m, r->a[7]);                                      /* 0x0B57B2 */
    r->a[7] += 4u;
    wr8(m, r->a[2], rd8(m, r->a[0] + 5u));                           /* 0x0B57B4 */
    r->a[7] += 4u;                                                   /* 0x0B57B8 */
    return 0;
}

/* ROM 0x0B57BA: Copy a raw packet to the sound ring. */
static int sub_0B57BA(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                                    /* 0x0B57BA */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));  /* 0x0B57BC */
    r->a[0] += 1u;
    goto L_0B57CA;                                                   /* 0x0B57BE */

L_0B57C0:
    wr8(m, r->a[1] + (uint32_t)(int16_t)r->d[1], rd8(m, r->a[0]));   /* 0x0B57C0 */
    r->a[0] += 1u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u));           /* 0x0B57C4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0x3FFu));       /* 0x0B57C6 */

L_0B57CA:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x0B57CA */
    if ((uint16_t)r->d[0] != 0xFFFFu)
        goto L_0B57C0;
    r->a[7] += 4u;                                                   /* 0x0B57CE */
    return 0;
}

/* ROM 0x0B57D0: Ignore the empty packet. */
static int sub_0B57D0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                   /* 0x0B57D0 */
    return 0;
}
