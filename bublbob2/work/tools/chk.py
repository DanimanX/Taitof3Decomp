#!/usr/bin/env python3
"""chk.py check|listing ADDR [draft.c]: GAME=bublbob2 scripts/check_ea.py, never accept."""
import os, sys, subprocess
if len(sys.argv) < 3 or sys.argv[1] not in ('check', 'listing'):
    sys.exit('usage: chk.py check|listing ADDR [draft.c]')
env = dict(os.environ, GAME='bublbob2')
sys.exit(subprocess.call([sys.executable, 'scripts/check_ea.py'] + sys.argv[1:], env=env))
