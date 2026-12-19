// Project site: reads site/data/progress.json (written by tools/progress_all.py) and draws the page.
const REPO = "bigmak94/red-steel-2-decomp";
const BRANCH = "master";
const GH = "https://github.com/" + REPO;

const BUCKETS = [
  ["exact", "Exact match", "--b-exact"],
  ["95-99", "95 to 99%", "--b-near"],
  ["80-95", "80 to 95%", "--b-mid"],
  ["<80", "Below 80%", "--b-far"],
  ["none", "No source or not compared", "--b-none"],
];

const $ = (s) => document.querySelector(s);
const fmt = (n) => n.toLocaleString("en-US");
const pct = (a, b, d = 1) => (b ? (100 * a / b).toFixed(d) + "%" : "-");
const el = (tag, attrs = {}, ...kids) => {
  const e = document.createElement(tag);
  for (const [k, v] of Object.entries(attrs)) {
    if (k === "class") e.className = v;
    else if (k === "text") e.textContent = v;
    else e.setAttribute(k, v);
  }
  for (const k of kids) e.append(k);
  return e;
};

document.querySelectorAll("[data-repo]").forEach((a) => (a.href = GH));
document.querySelectorAll("[data-issues]").forEach((a) => (a.href = GH + "/issues"));
document.querySelectorAll("[data-doc]").forEach((a) => (a.href = `${GH}/blob/${BRANCH}/${a.dataset.doc}`));

// One tooltip for every mark on the page.
const tip = $("#tip");
function showTip(text, x, y) {
  tip.textContent = text;
  tip.hidden = false;
  const r = tip.getBoundingClientRect();
  tip.style.left = Math.max(8, Math.min(x + 12, innerWidth - r.width - 8)) + "px";
  tip.style.top = Math.max(8, y - r.height - 12) + "px";
}
function hideTip() { tip.hidden = true; }
function hover(node, text) {
  node.addEventListener("pointermove", (e) => showTip(text, e.clientX, e.clientY));
  node.addEventListener("pointerleave", hideTip);
}
function focusTip(node, text) {
  node.addEventListener("focus", () => {
    const r = node.getBoundingClientRect();
    showTip(text, r.left, r.top);
  });
  node.addEventListener("blur", hideTip);
}

function bucketCounts(a) {
  const b = a.buckets || {};
  return {
    exact: b.exact || 0,
    "95-99": b["95-99"] || 0,
    "80-95": b["80-95"] || 0,
    "<80": b["<80"] || 0,
    none: (b["no source"] || 0) + (b.unscored || 0),
  };
}

function drawHeadline(d) {
  const t = d.total;
  $("#stamp").textContent = `Measured on ${d.date} at commit ${d.commit}, by compiling every source file and comparing each function with the original.`;
  $("#hero-pct").textContent = pct(t.exact, t.fns);
  $("#hero-sub").textContent = `${fmt(t.exact)} of ${fmt(t.fns)} functions`;
  const tiles = [
    ["Functions with source written", pct(t.written, t.fns), `${fmt(t.written)} of ${fmt(t.fns)}`],
    ["Code bytes matching exactly", pct(t.exact_bytes, t.bytes), `${(t.exact_bytes / 1048576).toFixed(2)} of ${(t.bytes / 1048576).toFixed(2)} MB`],
    ["Source files", fmt(d.files.length), d.compile_errors.length ? `${d.compile_errors.length} do not compile` : "all compile"],
    ["Work packets still open", fmt(d.packets.filter((p) => p.exact < p.nfn).length), `of ${fmt(d.packets.length)}`],
  ];
  const box = $("#tiles");
  for (const [label, value, sub] of tiles) {
    box.append(el("div", { class: "tile" }, el("div", { class: "tile-label", text: label }),
      el("div", { class: "tile-value", text: value }), el("div", { class: "tile-sub", text: sub })));
  }
}

function drawAreas(d) {
  const legend = $("#legend");
  for (const [, label, v] of BUCKETS) {
    legend.append(el("span", {}, el("i", { class: "swatch", style: `background:var(${v})` }), label));
  }
  const list = $("#areas");
  const table = $("#areas-table");
  table.append(el("thead", {}, el("tr", {}, el("th", { text: "Part" }), ...BUCKETS.map(([, l]) => el("th", { class: "num", text: l })),
    el("th", { class: "num", text: "Functions" }), el("th", { class: "num", text: "Exact, by code bytes" }))));
  const body = el("tbody");
  table.append(body);
  for (const a of d.areas) {
    const c = bucketCounts(a);
    const bar = el("div", { class: "seg-bar", tabindex: "0", role: "img" });
    const parts = [];
    for (const [key, label, v] of BUCKETS) {
      if (!c[key]) continue;
      const text = `${a.title}: ${label}, ${fmt(c[key])} functions (${pct(c[key], a.fns)})`;
      parts.push(`${label} ${fmt(c[key])}`);
      const seg = el("div", { class: "seg", style: `flex:${c[key]} 0 0;background:var(${v})` });
      hover(seg, text);
      bar.append(seg);
    }
    const summary = `${a.title}. ${parts.join(", ")}.`;
    bar.setAttribute("aria-label", summary);
    focusTip(bar, summary);
    const [name, where] = a.title.split(" (");
    list.append(el("div", { class: "meter-row" },
      el("div", { class: "meter-name" }, name, el("small", { text: `${fmt(a.fns)} functions${where ? ", " + where.replace(")", "") : ""}` })),
      bar, el("div", { class: "meter-value", text: pct(a.exact, a.fns) })));
    body.append(el("tr", {}, el("td", { text: a.title }), ...BUCKETS.map(([k]) => el("td", { class: "num", text: fmt(c[k]) })),
      el("td", { class: "num", text: fmt(a.fns) }), el("td", { class: "num", text: pct(a.exact_bytes, a.bytes) })));
  }
}

function drawSubsystems(d) {
  const engine = d.areas.find((a) => a.key === "engine");
  if (!engine) return;
  const list = $("#subsystems");
  const table = $("#subsystems-table");
  table.append(el("thead", {}, el("tr", {}, el("th", { text: "Subsystem" }), el("th", { class: "num", text: "Functions" }),
    el("th", { class: "num", text: "Written" }), el("th", { class: "num", text: "Exact" }), el("th", { class: "num", text: "Exact share" }))));
  const body = el("tbody");
  table.append(body);
  const parts = [...engine.parts].sort((x, y) => y.fns - x.fns);
  for (const p of parts) {
    const text = `${p.name}: ${fmt(p.exact)} of ${fmt(p.fns)} functions exact (${pct(p.exact, p.fns)}), ${fmt(p.written)} written`;
    const meter = el("div", { class: "meter", tabindex: "0", role: "img", "aria-label": text },
      el("i", { style: `width:${(100 * p.exact / p.fns).toFixed(1)}%` }));
    hover(meter, text);
    focusTip(meter, text);
    list.append(el("div", { class: "meter-row" }, el("div", { class: "meter-name", text: p.name }), meter,
      el("div", { class: "meter-value", text: pct(p.exact, p.fns, 0) })));
    body.append(el("tr", {}, el("td", { text: p.name }), el("td", { class: "num", text: fmt(p.fns) }),
      el("td", { class: "num", text: fmt(p.written) }), el("td", { class: "num", text: fmt(p.exact) }),
      el("td", { class: "num", text: pct(p.exact, p.fns) })));
  }
}

function drawStages(d) {
  const A = Object.fromEntries(d.areas.map((a) => [a.key, a]));
  const line = (a) => (a ? `${fmt(a.exact)} of ${fmt(a.fns)} functions exact, ${fmt(a.written)} written` : "");
  const doc = (path, text) => `<a href="${GH}/blob/${BRANCH}/${path}">${text}</a>`;
  const stages = [
    ["Decompile the game scripts", "doing",
      `The gameplay code (enemies, weapons, player, missions) lives in <code>Ai2CppWiiFinal.rso</code>. ${line(A.scripts)}.`,
      ["Finish the near misses, most of which differ only in register or stack order.",
        "Write the remaining large functions that have no source yet.",
        `Review the logic fixes flagged in ${doc("docs/FOLLOWUPS.txt", "the follow-up list")}.`]],
    ["Decompile the engine, the UI middleware and the libraries", "doing",
      `The LyN engine: ${line(A.engine)}. Magma UI, the Wii system layer and edgeAnim: ${line(A.magma)}. Every function in both has had a first pass.`,
      ["Follow up on the functions below 90%, starting with the renderer, camera, input and timing.",
        "Give real names to the engine functions still called <code>fn_XXXXXXXX</code>.",
        `Name the remaining SDK symbols so imported library code is counted (${doc("docs/MAIN_DOL_SDK_IMPORT.md", "import notes")}).`,
        "Bink video has no source and will be replaced, not decompiled."]],
    ["Link everything from source", "doing",
      "The scripts module already links entirely from source, and 154 of its 717 units are byte-identical including data. main.dol is not linked from source yet.",
      [`Fix data ownership in the remaining script units (${doc("docs/RELINK.md", "relink status")}, ${doc("docs/RELINK_WORKLIST.md", "per-file list")}).`,
        "Split main.dol into translation units and add its sources to the build.",
        "Define every string, table, vtable and static in source."]],
    ["Build a PC platform layer", "todo",
      "Reimplement the 521 SDK functions the game calls on top of PC libraries.",
      ["Graphics: run the engine's GX calls on aurora.", "Audio: a replacement for AX, MIX and the AXFX effects.",
        "Files and saves: read from the player's disc image, save to a folder.", "Video: FFmpeg for the Bink movies.",
        "Threads, timers and heaps on the host."]],
    ["Compile natively for x86-64 and ARM64", "todo",
      "Build the engine and scripts with a modern compiler and run the game flat on PC first.",
      ["Drop the load-time byte swaps; convert the raw console-format blocks.", "Fix 32-bit pointer assumptions in data structures.",
        "Replace paired-single math and undo the matching-only tricks marked PORT NOTE."]],
    ["Add VR", "todo",
      "OpenXR stereo rendering, six-degree head tracking and tracked controllers for sword and gun.",
      ["Per-eye view and projection in the render context.", "Frames driven by the headset's frame loop.",
        "Controller poses into the sword and aiming scripts.", "World-space HUD and menus, and comfort options."]],
  ];
  const label = { done: "Done", doing: "In progress", todo: "Not started" };
  const ol = $("#stages");
  stages.forEach(([title, st, text, items], i) => {
    const li = el("li", { class: "stage" });
    li.innerHTML = `<div class="stage-head"><h3>${i + 1}. ${title}</h3>
      <span class="status ${st}"><i class="dot" aria-hidden="true"></i>${label[st]}</span></div>
      <p>${text}</p><ul>${items.map((x) => `<li>${x}</li>`).join("")}</ul>`;
    ol.append(li);
  });
}

function drawPackets(d) {
  const open = d.packets.filter((p) => p.exact < p.nfn);
  const tbody = $("#packets-table tbody");
  const more = $("#p-more");
  const PAGE = 80;
  let shown = PAGE;
  let rows = open;

  function detail(p) {
    const td = el("td", { colspan: "7" });
    const links = p.files.map((f) => `<a href="${GH}/blob/${BRANCH}/${f}">${f}</a>`).join(", ");
    const head = el("p", { class: "detail-head" });
    head.innerHTML = `${p.open.length} open functions${p.difficulty ? `, rated ${p.difficulty}` : ""}. ` +
      (links ? `Files: ${links}. ` : "") + `Show it locally with <code>python tools/${p.id[0] === "P" ? "packet_prompt.py" : "packets_dol.py --show"} ${p.id}</code>.`;
    const ul = el("ul", { class: "fn-list" });
    for (const [name, score, size] of p.open) {
      ul.append(el("li", {}, el("span", { class: "pct", text: score === null ? "no source" : score < 0 ? "not compared" : score + "%" }),
        el("span", { class: "size", text: size + " B" }), el("code", { text: name })));
    }
    td.append(head, ul);
    return el("tr", { class: "detail" }, td);
  }

  function render() {
    tbody.textContent = "";
    for (const p of rows.slice(0, shown)) {
      const files = p.files.map((f) => f.split("/").pop()).slice(0, 2).join(", ") + (p.files.length > 2 ? ", ..." : "");
      const tr = el("tr", { class: "p-row", tabindex: "0", "aria-expanded": "false" },
        el("td", { text: p.id }), el("td", { text: p.sub }), el("td", { class: "num", text: p.nfn }),
        el("td", { class: "num", text: p.exact }), el("td", { class: "num", text: p.weak }),
        el("td", { class: "num", text: p.missing }), el("td", { class: "files", text: files }));
      const toggle = () => {
        const next = tr.nextElementSibling;
        if (next && next.classList.contains("detail")) { next.remove(); tr.setAttribute("aria-expanded", "false"); }
        else { tr.after(detail(p)); tr.setAttribute("aria-expanded", "true"); }
      };
      tr.addEventListener("click", toggle);
      tr.addEventListener("keydown", (e) => { if (e.key === "Enter" || e.key === " ") { e.preventDefault(); toggle(); } });
      tbody.append(tr);
    }
    more.hidden = rows.length <= shown;
    more.textContent = `Show more (${fmt(rows.length - shown)} left)`;
    $("#p-count").textContent = `${fmt(rows.length)} packets, ${fmt(rows.reduce((s, p) => s + p.nfn - p.exact, 0))} open functions`;
  }

  function apply() {
    const area = $("#f-area").value, kind = $("#f-kind").value, q = $("#f-q").value.trim().toLowerCase();
    rows = open.filter((p) => {
      if (area && p.id[0] !== area) return false;
      if (kind === "near" && (p.weak || p.missing)) return false;
      if (kind === "weak" && !p.weak) return false;
      if (kind === "missing" && !p.missing) return false;
      if (q && !(p.id.toLowerCase().includes(q) || p.sub.toLowerCase().includes(q) || p.files.some((f) => f.toLowerCase().includes(q)))) return false;
      return true;
    });
    shown = PAGE;
    render();
  }
  for (const id of ["#f-area", "#f-kind", "#f-q"]) $(id).addEventListener("input", apply);
  more.addEventListener("click", () => { shown += PAGE * 2; render(); });
  render();
}

fetch("site/data/progress.json")
  .then((r) => r.json())
  .then((d) => { drawHeadline(d); drawAreas(d); drawSubsystems(d); drawStages(d); drawPackets(d); })
  .catch((e) => { $("#stamp").textContent = "The progress data could not be loaded: " + e.message; });
