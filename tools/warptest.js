// Level warp test. Usage: ares-test tools/warptest.js ROM angrylion SYMS_JSON [maps,comma,sep] --timeout 1200
// SYMS_JSON: addresses of current_map next_map next_exit object_timer __osActiveQueue(aq) D_global_asm_8076AEF2(prev_map) D_global_asm_8076AEE2(exitflag) global_properties_bitfield(gpb) from nm. Needs writev32/writev16 in the ares fork.
// Level warp test: boot, mash into a game, then warp to each map by poking the
// state func_global_asm_805FF4D8 sets. Reports map/timer/STOPPED threads per level.
// args: rom renderer symsJSON
const [rom, rend, symsJ] = ares.args;
const S = JSON.parse(symsJ);
const h = x => (x >>> 0).toString(16);
ares.setRenderer(rend); ares.loadRom(rom); ares.resume();
const p1 = ares.controller(1);
const press = b => { p1.hold(b); ares.wait(0.1); p1.release(b); ares.wait(0.4); };
const rd = a => ares.readv32(a) >>> 0;
const map = () => rd(S.current_map), tmr = () => rd(S.object_timer);
function stopped() {
  const head = rd(S.aq); let t = head, n = 0, out = [];
  while (t && n++ < 32) {
    if ((rd(t + 0x10) >>> 16) == 1) {
      const sp = rd(t + 0xf4); let k = ""; for (let i = 0; i < 0x200; i += 4) k += h(rd(sp + i)) + " "; console.log("STACK", k);
      let r = ""; for (let j = 1; j < 32; j++) r += h(rd(t + 0x24 + (j - 1) * 8)) + " "; console.log("REGS", r);
      out.push("STOPPED id" + rd(t + 0x14) + " pc " + h(rd(t + 0x11c)) + " cause " + h(rd(t + 0x120)) + " bad " + h(rd(t + 0x124)) + " ra " + h(rd(t + 0x104)));
    }
    t = rd(t + 0xc); if (t == head || ares.readv32(t + 4) == -1) break;
  }
  return out;
}
ares.wait(25);
for (let t = 25; t < 70; t += 2) { press(t % 4 < 2 ? "Start" : "A"); press("A"); press("A"); press("B"); }
console.log("start map", h(map()), "timer", tmr(), stopped().join(" "));
const levels = ares.args[3] ? ares.args[3].split(",").map(Number) : [0xb0, 0x22, 7, 0x26, 0x1a, 0x1e, 0x30, 0x48, 0x57, 0xaa, 0x11, 8, 0xc5, 0x9a, 0x6f, 0x53, 0xc4];
for (const L of levels) {
  ares.writev32(S.next_map, L); ares.writev32(S.next_exit, 0);
  ares.writev16(S.prev_map, map()); ares.writev16(S.exitflag, 0);
  ares.writev32(S.gpb, rd(S.gpb) | 0x100);
  ares.wait(8);
  const t1 = tmr(); ares.wait(4); const t2 = tmr();
  // walk forward a bit so the player/camera code runs
  p1.axis && 0;
  const st = stopped();
  console.log("warp", h(L), "-> map", h(map()), "timer", t1, "->", t2, st.length ? st.join(" | ") : "ok");
  if (st.length) break;
}
ares.exit(0);
