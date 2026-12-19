# Capture brief: capture + translate uncaptured kaiserkn routines

First read kaiserkn/work/AGENT_BRIEF.md (conventions, check tool, pitfalls,
examples). Same rules: do NOT run git, do NOT edit kaiserkn/src, tests/,
scripts/, src/; do NOT run `check_ea.py accept`. Drafts go to
`kaiserkn/work/drafts/codex/kk_ADDR.c`. You MAY run any python3/shell you
need (including `python3 -c`).

The routines you get have no (or too few) captured calls, because the save
states never reach them (enemy types of later rounds, bosses, spawners).
You make captures yourself, then translate until BIT-EXACT.

## Capturing

- Gameplay capture: `python3 kaiserkn/work/tools/cap.py ADDR [N=30] [MAXF=1500] [STATES="..."]`
- Injected capture (synthetic calls, ~10 s):
  `python3 kaiserkn/work/tools/inj.py ADDR STATE HOOK [N=20] [MAXF=200] [F3_INJECT_STACK=..] [F3_INJECT_REGS=..] [F3_POKE32=..] [F3_POKE8=..]`
  At hook PC HOOK (reached every frame) ADDR is called once per frame with
  the game's registers there; you override registers/stack args.
  Default hook: 000276 (main loop, every frame, user mode), e.g.
  `python3 kaiserkn/work/tools/inj.py ADDR P_play2500 000276 F3_INJECT_REGS=A0=...`.
  Better hooks are the callers' own loops (the object runner that calls
  ADDR's siblings), so registers like A0/A4 hold a live object.
- Captures replace kaiserkn/work/ram/fn_ADDR_*; check with
  `python3 kaiserkn/work/tools/chk.py listing ADDR` / `check ADDR draft`.
- Work RAM: A5 = 0x410000. Find the caller (search the ROM
  kaiserkn/work/maincpu.bin for jsr/bsr/pointer tables to ADDR) to learn what
  arguments it really gets, and use realistic ones (e.g. a live enemy slot):
  pass several values with "|" so different branches run.
- A capture is only accepted if a do-nothing function would fail it
  ("weak capture"); choose inputs so the routine does real work, and cover
  its main branches (more pairs, several arg sets). A routine whose inputs
  make it crash or never return: skip it.
- Skip routines using Line-A opcodes ($Axxx), input ports 0x4A0000, or waits
  for VBlank (see AGENT_BRIEF.md).
- Callees: only call functions declared in kaiserkn/src/kk_auto.h. Untranslated
  callee in a reached path: translate it too inside your draft as a static
  function with its own `/* ROM 0xSUB: */` header, or `return -1` there.

## Report

For each ADDR, one line: `ADDR RESULT-line | recipe (inj.py/cap.py args used)`.
Also keep every successful recipe (inj.py logs it to kaiserkn/work/inj_recipes.tsv).
## States

kaiserkn save states: A_attract1000 A_attract2400 A_attract4000 (demo), P_select
(character select), P_play2500 P_play3500 P_play5000 P_play7000 (1P vs CPU),
V_vs3000 V_vs6000 (2P versus).

## TRAMOS: tareas que ceden con `jsr $A86` (espera de cuadro)

Una rutina que llama a `jsr $A86.w` es el cuerpo de una TAREA: `000A86` guarda D0-D7/A0-A6 en la
pila de la tarea y pasa a otra; un cuadro después la tarea sigue justo después de ese `jsr`. Nunca
"retorna", así que `cap.py` (salida en el rts) da 0 pares. Se verifica POR TRAMOS: desde un punto de
reanudación (la entrada de la rutina, o la instrucción que sigue a cada `jsr $A86`) hasta la
siguiente llegada a `000A86`. Herramienta: `python3 kaiserkn/work/tools/seg.py`.

1. `seg.py list FUNC`: los puntos de reanudación de FUNC.
2. `seg.py cap FUNC all [N=20] [MAXF=1500] [STATES="P_play2500 ..."]`: captura natural; cada par
   empieza en el primer punto de reanudación de FUNC que se alcanza y termina en 000A86 (la
   columna PC del regs.tsv dice cuál). Escribe kaiserkn/work/ram/seg_FUNC_* y kaiserkn/work/seg_map.tsv.
   Si da 0 pares, la tarea no corre en esos estados: mira kaiserkn/work/survey/hit_<ESTADO>.tsv
   (primer cuadro en que corrió cada PC) y sube MAXF por encima de ese cuadro, o prueba otros estados
   (P_play2500 P_play3500 P_play5000 P_play7000 A_attract1000 A_attract2400 A_attract4000 P_select
   V_vs3000 V_vs6000 P_s11_10000 P_s11_16000 P_s11_22000 P_s12_12000 P_s12_20000 P_s12_28000
   V_s13_9000 V_s13_15000 P_s14_4500 P_s14_8000). `seg.py cap FUNC RESUME` captura un solo punto
   (archivo seg_RESUME_*), útil para tramos que `all` no recoge; puedes tener varias capturas por FUNC.
   Otra salida además de 000A86 (p. ej. el rts final): `EXIT=000A86,XXXXXX`.
3. El C (firma normal `int Kk_FUNC(const f3mem_t *m, f3regs_t *r)`, cabecera `/* ROM 0xFUNC: ... */`):
   - empieza en `r->pc`: `switch (r->pc) { case 0xFUNC: goto L_FUNC; case 0x<resume>: goto L_<resume>; ... }`
     (con r->pc == un punto de reanudación, los registros y la pila son los que la tarea tenía tras el `jsr $A86`);
   - en cada `jsr $A86.w`: `push_long(m, r, <dirección de la instrucción siguiente>); r->pc = 0x000A86u; return 0;`
     (los argumentos que la rutina empuja antes del jsr quedan en la pila, como en la ROM);
   - otra salida listada en EXIT: deja los registros como la ROM y `r->pc = <esa dirección>; return 0;`
   - un camino que ninguna captura alcanza: tradúcelo igual si puedes; si no, comentario
     `(no capture reaches it yet)` y `return -1;` (cuenta como no decompilado, nunca como acierto).
   - Se comparan D0-D7, A0-A6, SP, PC y toda la RAM (también la pila por debajo de SP).
4. `seg.py check FUNC drafts/.../kk_FUNC.c` hasta `RESULT FUNC: BIT-EXACT on N segments`.
   Deja el draft en tu carpeta de drafts como siempre; el orquestador lo acepta con `seg.py accept`
   (rechaza capturas débiles: si un stub que solo cede o solo retorna pasa todos los tramos, no vale).
Si una callee (no la propia rutina) es la que llama a `$A86`, el tramo termina dentro de esa callee:
tradúcela como helper estático hasta ese punto, o captura solo los tramos que no pasan por ella.
