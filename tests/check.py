"""Use the native C compiler to test the mapping, scenes and actual BSP encoder."""
from pathlib import Path
from itertools import product
from tempfile import TemporaryDirectory
import os
import subprocess
import sys

base = Path(__file__).resolve().parents[1]
os.chdir(base)
cases = [()] + [
    ('ARM_ZERO_AT_TARGET=%d'%r, 'ARM_ZERO_AT_TOP=%d'%t, 'ARM_SNAKE=%d'%s)
    for r,t,s in product((0,1), repeat=3)
] + [('TRIAL_PHOTO_MS=0','TRIAL_POSITION=%d'%p) for p in range(1,6)]
with TemporaryDirectory() as tmp:
    exe = Path(tmp) / 'bench'
    for i,opts in enumerate(cases):
        subprocess.run(['cc','-std=c99','-Wall','-Wextra','-Werror','-O2',
            '-Itests','-Ibsp','-Iapplication','-Iconfig',
            *['-D'+o for o in opts],'tests/bench.c','application/arm_trial.c',
            'bsp/bsp_ws2812.c','-o',exe],check=True)
        subprocess.run([exe, *(sys.argv[1:2] if i==0 else [])],check=True)
    print('Passed: default, 8 wiring options, 5 show positions, 2 cycles each.')
