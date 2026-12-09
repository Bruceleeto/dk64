#!/usr/bin/env python3
"""Boot a ROM headless in ares-test and report whether the game is alive.

Samples the CPU PC and the OS frame counter every half second of emulated time,
and names the function the PC is in, using the ELF's symbols. No window and no
screenshots: everything comes from RDRAM and CPU state.

    python3 tools/boottest.py [ROM] [--elf ELF] [--seconds N]

ARES_TEST overrides the path to the ares-test binary.
"""
import argparse
import bisect
import json
import os
import subprocess
import sys
import tempfile

ARES_TEST = os.environ.get('ARES_TEST', '/home/bruce/Downloads/ares-64/build_headless/test-runner/ares-test')

SCRIPT = r'''
const [rom, seconds, watchJson, stepArg] = ares.args;
const step = Number(stepArg);
const watch = JSON.parse(watchJson);
ares.setRenderer("none");
ares.loadRom(rom);
ares.resume();
const steps = Math.round(Number(seconds) / step);
for (let i = 0; i < steps; i++) {
  ares.wait(step);
  const vals = {};
  for (const [name, addr] of Object.entries(watch)) vals[name] = ares.read32(addr);
  console.log("SAMPLE " + JSON.stringify({t: (i + 1) * step, vi: ares.frameCount(), pc: ares.cpuPC(), ra: ares.cpuReg(31), a0: ares.cpuReg(4), s0: ares.cpuReg(16), sp: ares.cpuReg(29), vals}));
}
'''


def load_symbols(elf):
    out = subprocess.run(['mips-linux-gnu-nm', '-n', elf], capture_output=True, text=True, check=True).stdout
    funcs, data = [], {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) != 3:
            continue
        addr, kind, name = int(parts[0], 16), parts[1], parts[2]
        data[name] = addr
        if kind in 'Tt' and not name.startswith('.') and not name.endswith(('_VRAM', '_TEXT_START', '_TEXT_END')):
            funcs.append((addr, name))
    funcs.sort()
    return funcs, data


def symbolize(funcs, pc):
    i = bisect.bisect_right([a for a, _ in funcs], pc) - 1
    if i < 0:
        return hex(pc)
    addr, name = funcs[i]
    return f'{name}+0x{pc - addr:X}'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('rom', nargs='?', default='build/us/donkeykong64.us.z64')
    ap.add_argument('--elf', default='build/us/donkeykong64.us.elf')
    ap.add_argument('--seconds', type=float, default=10)
    ap.add_argument('--timeout', type=int, default=300)
    ap.add_argument('--step', type=float, default=0.5, help='seconds between samples')
    ap.add_argument('--watch', action='append', default=[], help='extra symbol to sample (32-bit read)')
    args = ap.parse_args()

    funcs, data = load_symbols(args.elf)
    # osdata frame counter: D_global_asm_80767A40 + 0x284 (see func_global_asm_80600674)
    watch = {}
    if 'D_global_asm_80767A40' in data:
        watch['frame_count'] = data['D_global_asm_80767A40'] + 0x284
    for name in ('object_timer', 'current_map', *args.watch):
        if name in data:
            watch[name] = data[name]

    with tempfile.NamedTemporaryFile('w', suffix='.js', delete=False) as f:
        f.write(SCRIPT)
        script = f.name
    proc = subprocess.run([ARES_TEST, script, os.path.abspath(args.rom), str(args.seconds), json.dumps(watch), str(args.step),
                           '--timeout', str(args.timeout)], capture_output=True, text=True)
    os.unlink(script)

    samples = []
    for line in proc.stdout.splitlines():
        if line.startswith('SAMPLE '):
            samples.append(json.loads(line[7:]))
        elif line.strip():
            print('log:', line)
    if proc.returncode != 0:
        print(f'ares-test exited {proc.returncode}:', proc.stderr.strip()[-2000:])
    prev = None
    for s in samples:
        vals = ' '.join(f'{k}={v:#x}' for k, v in s['vals'].items())
        print(f"t={s['t']:6.2f}s vi={s['vi']:5d} pc={symbolize(funcs, s['pc']):36s} ra={symbolize(funcs, s['ra']):36s} a0={s['a0']:08X} s0={s['s0']:08X} sp={s['sp']:08X} {vals}")
    if not samples:
        sys.exit(2)
    first, last = samples[0]['vals'], samples[-1]['vals']
    alive = 'frame_count' in last and last['frame_count'] != first.get('frame_count')
    timer = 'object_timer' in last and last['object_timer'] != first.get('object_timer')
    print('frame counter advancing:', alive, '| object_timer advancing:', timer)
    sys.exit(0 if timer else 1)


if __name__ == '__main__':
    main()
