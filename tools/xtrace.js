// ares-test script: record a CPU execution trace from power-on.
// Needs the debug-tools ares-test build (see CLAUDE.md).
//   ares-test tools/xtrace.js ROM OUT.xtrace SECONDS
const [rom, out, secs] = ares.args;
ares.setRenderer("none");
ares.loadRom(rom);
ares.cpuTraceStart(out, {maxBytes: 2 ** 31});
ares.resume();
ares.wait(Number(secs));
console.log(JSON.stringify(ares.cpuTraceStop()));
