     /* ROM 0x0B1B7A: store A4 at A4+0x2D6D, store A6 at table indexed by D3*4, test word at A4 */
     #include "gl_auto.h"

     int Gl_0B1B7A(const f3mem_t *m, f3regs_t *r)
     {
         uint32_t sp = r->a[7];
         uint32_t a4 = r->a[4];
         uint32_t a6 = r->a[6];
         uint32_t d3 = r->d[3];

         /* 0x0B1B7A move.l a4, $2d6d(a4) */
         wr32(m, a4 + 0x2D6Du, a4);

         /* 0x0B1B7E move.w a6, ([$39d0], d3.w * 4, disp) */
         /* Note: disassembly shows a large displacement artifact; assuming 0 or standard indexed mode */
         uint32_t base = rd32(m, 0x39D0u);
         uint32_t addr = base + (d3 & 0xFFFFu) * 4u;
         wr16(m, addr, a6 & 0xFFFFu);

         /* 0x0B1B88 tst.w (a4) */
         (void)rd16(m, a4);

         /* 0x0B1B8A rts */
         r->a[7] = sp + 4u;
         return 0;
     }
     