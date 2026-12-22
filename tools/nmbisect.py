#!/usr/bin/env python3
"""Find which NON_MATCHING C function breaks the game.

Every function wrapped in `#if !defined(NONMATCHING) || defined(NMOFF_<name>)`
can be switched back to asm with NM_OFF. This bisects over them (assumes one
culprit; rerun after fixing it), building with only half enabled each step and
running tools/boottest.py. Pass = reaches current_map 0x4C (the menu map) by
20 s with object_timer still ticking.

  python3 tools/nmbisect.py [name ...]   # default: every NMOFF_ function in src
  python3 tools/nmbisect.py --play [name ...]  # pass = no crashed (STOPPED) thread after
                                         # 60 s of scripted play (tools/playtest.js)
  python3 tools/nmbisect.py --demote     # repeat; each culprit that is an m2c draft is
                                         # switched back to NMDRAFT (asm) until it boots
"""
import os
import re, subprocess, sys

PLAY = '--play' in sys.argv
if PLAY:
    sys.argv.remove('--play')
ARES_TEST = os.environ.get('ARES_TEST', 'ares-test')  # the ares fork's headless test runner


def plays():
    """60 s of mashed input into a new game; False if any thread faulted."""
    nm = subprocess.run(['mips-linux-gnu-nm', 'build/us/donkeykong64.us.elf'], capture_output=True, text=True).stdout
    aq = '0x' + next(l.split()[0] for l in nm.splitlines() if l.endswith(' __osActiveQueue'))
    r = subprocess.run([ARES_TEST, 'tools/playtest.js', 'build/us/donkeykong64.us.z64', '61', aq, '--timeout', '900'],
                       capture_output=True, text=True)
    states = re.findall(r'^THREAD \S+ id \d+ state (\d+)', r.stdout, re.M)
    return bool(states) and '1' not in states

def nm_functions():
    out = subprocess.run("grep -rhoE 'NMOFF_\\w+' src imported", shell=True, capture_output=True, text=True).stdout
    return sorted(set(n[len('NMOFF_'):] for n in out.split()))

def boots(enabled, everything):
    off = [n for n in everything if n not in enabled]
    files = subprocess.run("grep -rlE 'NMOFF_' src imported", shell=True, capture_output=True, text=True).stdout.split()
    subprocess.run(['touch'] + files)
    r = subprocess.run(['make', '-j16', 'NON_MATCHING=1', 'NM_OFF=' + ' '.join(off)], capture_output=True, text=True)
    if r.returncode:
        print(r.stdout[-2000:] + r.stderr[-2000:]); raise SystemExit('build failed')
    if PLAY:
        ok = plays()
        print(('PLAYS ' if ok else 'CRASH ') + ' '.join(enabled), flush=True)
        return ok
    r = subprocess.run([sys.executable, 'tools/boottest.py', '--seconds', '20', '--step', '5'], capture_output=True, text=True)
    ts = re.findall(r'object_timer=0x([0-9a-f]+)', r.stdout)
    ms = re.findall(r'current_map=0x([0-9a-f]+)', r.stdout)
    ok = bool(ts) and ms[-1] == '4c' and int(ts[-1], 16) > 0x20
    print(('BOOTS ' if ok else 'HANGS ') + ' '.join(enabled), flush=True)
    return ok

def find_culprit(cand, everything):
    if boots(cand, everything):
        return None
    while len(cand) > 1:
        half = cand[:len(cand) // 2]
        cand = half if not boots(half, everything) else cand[len(cand) // 2:]
    return cand[0]


def demote(name):
    """Switch an m2c draft back to NMDRAFT (asm in every build). False if not a draft."""
    import glob
    for p in glob.glob('src/**/*.c', recursive=True):
        text = open(p, errors='replace').read()
        guard = f'#if !defined(NONMATCHING) || defined(NMOFF_{name})\n'
        i = text.find(guard)
        if i >= 0 and '// m2c draft, not yet verified' in text[i:i + 400]:
            open(p, 'w').write(text.replace(guard, f'#if 1 // NMDRAFT {name}\n', 1))
            return True
    return False


def main():
    args = sys.argv[1:]
    if args[:1] == ['--demote']:
        demoted = []
        while True:
            everything = nm_functions()
            c = find_culprit(everything, everything)
            if c is None:
                print('BOOTS with everything left enabled; demoted:', ' '.join(demoted) or 'none')
                return
            if not demote(c):
                print('CULPRIT', c, 'is not an m2c draft: fix it by hand'); return
            demoted.append(c)
            with open('tools/m2c_broken.txt', 'a') as f:  # tools/m2c_draft.py promote skips these
                f.write(f'{c}  breaks the boot test\n')
            print('DEMOTED', c, flush=True)
    everything = nm_functions()
    c = find_culprit(args or everything, everything)
    print('all of them boot' if c is None else f'CULPRIT {c}')

if __name__ == '__main__':
    main()
