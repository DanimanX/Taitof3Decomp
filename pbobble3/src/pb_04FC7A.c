/* ROM 0x04FC7A: draw 20 consecutive 0x24-row RLE tilemap strips into 0x613000..0x61304C via Pb_005430. */
#include "pb_auto.h"

static int strip_04FC7A(const f3mem_t *m, f3regs_t *r, uint32_t vram, uint32_t src, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0x0024u);
    push_long(m, r, vram);
    push_long(m, r, src);
    push_long(m, r, ret_pc);
    rc = Pb_005430(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 0x10u;
    return 0;
}

int Pb_04FC7A(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint32_t vram;
        uint32_t src;
        uint32_t ret_pc;
    } strips[20] = {
        { 0x00613000u, 0x0016B61Au, 0x0004FC96u }, /* 0x04FC7A..0x04FC96 */
        { 0x00613004u, 0x0016B622u, 0x0004FCB6u }, /* 0x04FC9A..0x04FCB6 */
        { 0x00613008u, 0x0016B62Au, 0x0004FCD6u }, /* 0x04FCBA..0x04FCD6 */
        { 0x0061300Cu, 0x0016B632u, 0x0004FCF6u }, /* 0x04FCDA..0x04FCF6 */
        { 0x00613010u, 0x0016B63Au, 0x0004FD16u }, /* 0x04FCFA..0x04FD16 */
        { 0x00613014u, 0x0016B642u, 0x0004FD36u }, /* 0x04FD1A..0x04FD36 */
        { 0x00613018u, 0x0016B64Au, 0x0004FD56u }, /* 0x04FD3A..0x04FD56 */
        { 0x0061301Cu, 0x0016B652u, 0x0004FD76u }, /* 0x04FD5A..0x04FD76 */
        { 0x00613020u, 0x0016B65Au, 0x0004FD96u }, /* 0x04FD7A..0x04FD96 */
        { 0x00613024u, 0x0016B662u, 0x0004FDB6u }, /* 0x04FD9A..0x04FDB6 */
        { 0x00613028u, 0x0016B66Au, 0x0004FDD6u }, /* 0x04FDBA..0x04FDD6 */
        { 0x0061302Cu, 0x0016B672u, 0x0004FDF6u }, /* 0x04FDDA..0x04FDF6 */
        { 0x00613030u, 0x0016B67Au, 0x0004FE16u }, /* 0x04FDFA..0x04FE16 */
        { 0x00613034u, 0x0016B682u, 0x0004FE36u }, /* 0x04FE1A..0x04FE36 */
        { 0x00613038u, 0x0016B68Au, 0x0004FE56u }, /* 0x04FE3A..0x04FE56 */
        { 0x0061303Cu, 0x0016B692u, 0x0004FE76u }, /* 0x04FE5A..0x04FE76 */
        { 0x00613040u, 0x0016B69Au, 0x0004FE96u }, /* 0x04FE7A..0x04FE96 */
        { 0x00613044u, 0x0016B6A2u, 0x0004FEB6u }, /* 0x04FE9A..0x04FEB6 */
        { 0x00613048u, 0x0016B6AAu, 0x0004FED6u }, /* 0x04FEBA..0x04FED6 */
        { 0x0061304Cu, 0x0016B6B2u, 0x0004FEF6u }  /* 0x04FEDA..0x04FEF6 */
    };

    for (int i = 0; i < 20; i++) {
        int rc = strip_04FC7A(m, r, strips[i].vram, strips[i].src, strips[i].ret_pc);
        if (rc < 0) {
            return rc;
        }
    }

    r->a[7] += 4u;                                  /* 0x04FEFA rts */
    return 0;
}
