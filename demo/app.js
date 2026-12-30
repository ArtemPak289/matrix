const $ = (s) => document.querySelector(s),
  form = $("form"),
  result = $("output");
let seq = 0;
async function run(e) {
  e?.preventDefault();
  const id = ++seq;
  $("#alert").textContent = "";
  try {
    const r = await fetch("/run", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(inputs()),
      signal: AbortSignal.timeout(5000),
    });
    const data = await r.json();
    if (id !== seq) return;
    if (data.error) throw Error(data.error);
    show(data);
  } catch (error) {
    if (id === seq) {
      result.textContent = "—";
      $("#alert").textContent = error.message;
    }
  }
}
form.onsubmit = run;
const size = $("#size"),
  op = $("#op");
function fields() {
  const n = +size.value;
  const group = $("#cells");
  group.replaceChildren();
  group.className = "grid n" + n;
  for (let i = 0; i < n * n; i++) {
    const cell = document.createElement("input");
    cell.required = true;
    cell.type = "number";
    cell.step = "any";
    cell.min = -1e6;
    cell.max = 1e6;
    cell.value =
      n === 3
        ? [2, 1, 0, 1, 3, 1, 0, 1, 2][i]
        : i % (n + 1) === 0
          ? 3
          : i % n === 1
            ? 1
            : 0;
    cell.setAttribute(
      "aria-label",
      "Row " + (Math.floor(i / n) + 1) + " column " + ((i % n) + 1),
    );
    group.append(cell);
  }
}
function inputs() {
  return {
    n: +size.value,
    values: [...document.querySelectorAll("input")].map((c) => c.value),
    op: op.value,
  };
}
function show({ det, values }) {
  $("#symbol").textContent = {
    inverse_matrix: "A⁻¹",
    mult_matrix: "A²",
    transpose: "Aᵀ",
    determinant: "| A |",
  }[op.value];
  $("#det").textContent = +det.toPrecision(7);
  result.className = "grid " + (values ? "n" + size.value : "");
  result.replaceChildren();
  for (const x of values || [det]) {
    const cell = document.createElement("span");
    cell.textContent = +x.toPrecision(5);
    cell.title = x;
    result.append(cell);
  }
}
form.oninput = () => {
  seq++;
  result.textContent = "—";
  $("#det").textContent = "—";
  $("#alert").textContent = "";
};
op.onchange = () => form.requestSubmit();
size.onchange = $("#reset").onclick = () => {
  fields();
  run();
};
fields();
run();
