/* ROM 0x00442C: mark the active tasks in this list for reactivation. */
#include "gl_auto.h"

int Gl_00442C(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t task_id;
        uint32_t return_pc;
    } calls[] = {
        {0x06u, 0x004436u},  /* 0x00442C move.w; 0x004430 jsr; 0x004436 addq.l */
        {0x09u, 0x004442u},  /* 0x004438 move.w; 0x00443C jsr; 0x004442 addq.l */
        {0x0Au, 0x00444Eu},  /* 0x004444 move.w; 0x004448 jsr; 0x00444E addq.l */
        {0x13u, 0x00445Au},  /* 0x004450 move.w; 0x004454 jsr; 0x00445A addq.l */
        {0x08u, 0x004466u},  /* 0x00445C move.w; 0x004460 jsr; 0x004466 addq.l */
        {0x04u, 0x004472u},  /* 0x004468 move.w; 0x00446C jsr; 0x004472 addq.l */
        {0x07u, 0x00447Eu},  /* 0x004474 move.w; 0x004478 jsr; 0x00447E addq.l */
        {0x01u, 0x00448Au},  /* 0x004480 move.w; 0x004484 jsr; 0x00448A addq.l */
        {0x0Bu, 0x004496u},  /* 0x00448C move.w; 0x004490 jsr; 0x004496 addq.l */
        {0x11u, 0x0044A2u},  /* 0x004498 move.w; 0x00449C jsr; 0x0044A2 addq.l */
        {0x0Cu, 0x0044AEu},  /* 0x0044A4 move.w; 0x0044A8 jsr; 0x0044AE addq.l */
    };

    for (unsigned i = 0; i < sizeof(calls) / sizeof(calls[0]); ++i) {
        push_word(m, r, calls[i].task_id);
        push_long(m, r, calls[i].return_pc);
        if (Gl_0015D4(m, r) != 0) {
            return -1;
        }
        r->a[7] += 2u;
    }

    r->a[7] += 4u;          /* 0x0044B0 rts */
    return 0;
}
