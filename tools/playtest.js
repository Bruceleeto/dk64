// Headless crash check (tools/gccbisect.py --play): boot, mash Start/A/B into a
// new game, then list the threads. A STOPPED thread (state 1) means a CPU fault.
// args: rom seconds __osActiveQueue
const [rom, secs, aq] = ares.args;
ares.setRenderer("none");
ares.loadRom(rom);
ares.resume();
const p1 = ares.controller(1), h = x => (x >>> 0).toString(16);
const press = b => { p1.hold(b); ares.wait(0.1); p1.release(b); ares.wait(0.4); };
ares.wait(25);
for (let t = 25; t < Number(secs); t += 2) { press(t % 4 < 2 ? "Start" : "A"); press("A"); press("A"); press("B"); }
const head = ares.readv32(Number(aq)) >>> 0;
let t = head, n = 0;
while (t && n++ < 32) {
  const st = ares.readv32(t + 0x10) >>> 16;
  console.log("THREAD", h(t), "id", ares.readv32(t + 0x14), "state", st, "pc", h(ares.readv32(t + 0x11c)), "cause", h(ares.readv32(t + 0x120)), "bad", h(ares.readv32(t + 0x124)), "ra", h(ares.readv32(t + 0x104)), "sp", h(ares.readv32(t + 0xf4)));
  t = ares.readv32(t + 0xc) >>> 0;
  if (t == head || ares.readv32(t + 4) == -1) break;
}
