// ============================================================================
// KARAKTER POKEMON 3D & VEKTOR ORIGINAL (BEBAS HAK CIPTA)
// ============================================================================
const SPRITE_KEYS = [
  { key: "fire-drake", label: "Ignis Drake", png: "assets/sprites/fire-drake.png" },
  { key: "sky-bird", label: "Aero Wing", png: "assets/sprites/sky-bird.png" },
  { key: "spark-lynx", label: "Volt Lynx", png: "assets/sprites/spark-lynx.png" },
  { key: "leaf-tort", label: "Sprout Shell", png: "assets/sprites/leaf-tort.png" },
  { key: "aqua-fin", label: "Aqua Fin", png: "assets/sprites/aqua-fin.png" },
  { key: "shade-wisp", label: "Shade Wisp", png: "assets/sprites/shade-wisp.png" },
  { key: "swift-fox", label: "Swift Tail", png: null },
  { key: "mecha-claw", label: "Mecha Claw", png: null }
];

function inferSpriteKey(poke) {
  if (poke && poke.sprite) return poke.sprite;
  const tipe = ((poke && poke.tipe) || "").toLowerCase();
  if (tipe.includes("fire")) return "fire-drake";
  if (tipe.includes("fly")) return "sky-bird";
  if (tipe.includes("elec")) return "spark-lynx";
  if (tipe.includes("grass")) return "leaf-tort";
  if (tipe.includes("water")) return "aqua-fin";
  if (tipe.includes("ghost") || tipe.includes("dark")) return "shade-wisp";
  if (tipe.includes("steel")) return "mecha-claw";
  return "swift-fox";
}

function renderFallback3DSvg(spriteKey) {
  if (spriteKey === "mecha-claw") {
    return `
      <svg viewBox="0 0 160 160" xmlns="http://www.w3.org/2000/svg">
        <defs>
          <radialGradient id="metalGrad" cx="35%" cy="30%" r="70%">
            <stop offset="0%" stop-color="#e2e8f0"/>
            <stop offset="55%" stop-color="#64748b"/>
            <stop offset="100%" stop-color="#1e293b"/>
          </radialGradient>
        </defs>
        <rect x="44" y="68" width="72" height="62" rx="20" fill="url(#metalGrad)" stroke="#94a3b8" stroke-width="2"/>
        <rect x="52" y="30" width="56" height="44" rx="16" fill="url(#metalGrad)" stroke="#cbd5e1" stroke-width="2"/>
        <rect x="61" y="45" width="38" height="14" rx="7" fill="#091224"/>
        <circle cx="71" cy="52" r="4.5" fill="#22d3ee"/>
        <circle cx="89" cy="52" r="4.5" fill="#22d3ee"/>
        <circle cx="80" cy="98" r="10" fill="#0ea5e9" opacity="0.85"/>
        <polygon points="28,92 46,82 46,108" fill="#94a3b8"/>
        <polygon points="132,92 114,82 114,108" fill="#94a3b8"/>
      </svg>`;
  }
  return `
    <svg viewBox="0 0 160 160" xmlns="http://www.w3.org/2000/svg">
      <defs>
        <radialGradient id="foxGrad" cx="38%" cy="30%" r="70%">
          <stop offset="0%" stop-color="#e9d5ff"/>
          <stop offset="60%" stop-color="#a855f7"/>
          <stop offset="100%" stop-color="#581c87"/>
        </radialGradient>
      </defs>
      <path d="M106 114 Q146 92 136 60 Q118 72 112 98 Z" fill="url(#foxGrad)"/>
      <polygon points="52,48 40,14 70,36" fill="url(#foxGrad)"/>
      <polygon points="108,48 120,14 90,36" fill="url(#foxGrad)"/>
      <ellipse cx="80" cy="100" rx="30" ry="34" fill="url(#foxGrad)"/>
      <ellipse cx="80" cy="105" rx="18" ry="22" fill="#faf5ff"/>
      <circle cx="80" cy="58" r="24" fill="url(#foxGrad)"/>
      <circle cx="71" cy="54" r="4.5" fill="#0f172a"/><circle cx="72" cy="52.5" r="1.6" fill="#fff"/>
      <circle cx="89" cy="54" r="4.5" fill="#0f172a"/><circle cx="90" cy="52.5" r="1.6" fill="#fff"/>
      <path d="M74 64 Q80 70 86 64" stroke="#3b0764" stroke-width="2.5" fill="none" stroke-linecap="round"/>
    </svg>`;
}

function renderCreatureVisual(spriteKey, altText = "Pokemon") {
  const found = SPRITE_KEYS.find((s) => s.key === spriteKey);
  if (found && found.png) {
    return `<img src="${found.png}" alt="${altText}" />`;
  }
  return renderFallback3DSvg(spriteKey);
}

// ============================================================================
// STATE & AUDIO (BGM)
// ============================================================================
let gState = { party: [], pcbox: [], maxParty: 6, maxMoves: 4 };
let pendingAddParams = null;

const bgmAudio = document.getElementById("bgmAudio");
const btnBgmToggle = document.getElementById("btnBgmToggle");
const bgmIcon = document.getElementById("bgmIcon");
const bgmLabel = document.getElementById("bgmLabel");
let bgmStartedOnce = false;

function updateBgmUI() {
  const playing = !bgmAudio.paused;
  bgmIcon.textContent = playing ? "🔊" : "🔇";
  bgmLabel.textContent = playing ? "BGM: ON" : "BGM: OFF";
  btnBgmToggle.classList.toggle("playing", playing);
}

function tryStartBgm() {
  if (bgmStartedOnce) return;
  bgmAudio.volume = 0.35;
  bgmAudio.play().then(() => {
    bgmStartedOnce = true;
    updateBgmUI();
  }).catch(() => {
    updateBgmUI();
  });
}

btnBgmToggle.addEventListener("click", (e) => {
  e.stopPropagation();
  bgmStartedOnce = true;
  if (bgmAudio.paused) {
    bgmAudio.volume = 0.35;
    bgmAudio.play().then(updateBgmUI).catch(() => {});
  } else {
    bgmAudio.pause();
    updateBgmUI();
  }
});

// ============================================================================
// API HELPERS
// ============================================================================
async function apiGet(url) {
  const res = await fetch(url);
  return res.json();
}

async function apiPost(url, paramsObj) {
  const body = new URLSearchParams(paramsObj).toString();
  const res = await fetch(url, {
    method: "POST",
    headers: { "Content-Type": "application/x-www-form-urlencoded" },
    body
  });
  return res.json();
}

function showToast(msg, isOk = true) {
  if (!msg) return;
  const el = document.getElementById("toastBanner");
  el.textContent = msg;
  el.className = "toast " + (isOk ? "ok" : "err");
}

// ============================================================================
// RENDER LOBBY & MODAL VIEWS
// ============================================================================
function renderLobbyLead() {
  const container = document.getElementById("leadSpriteContainer");
  const nameEl = document.getElementById("leadNameText");
  const metaEl = document.getElementById("leadMetaText");
  if (gState.party.length === 0) {
    container.innerHTML = "";
    nameEl.textContent = "Party Kosong";
    metaEl.textContent = "Tambahkan Pokemon di Pokemon Management";
    return;
  }
  const lead = gState.party[0];
  container.innerHTML = renderCreatureVisual(inferSpriteKey(lead), lead.namaPokemon);
  nameEl.textContent = `#${lead.idPokemon} ${lead.namaPokemon}`;
  metaEl.textContent = `Lv.${lead.level} · ${lead.tipe} · HP ${lead.hp}/${lead.maxHP}`;
}

function renderPartyList(listOverride = null) {
  const list = listOverride || gState.party;
  const grid = document.getElementById("partyGrid");
  if (list.length === 0) {
    grid.innerHTML = `<div class="poke-card">Party kosong atau tidak ada hasil pencarian.</div>`;
    return;
  }

  grid.innerHTML = list.map((p) => {
    const pct = Math.max(0, Math.min(100, Math.round((p.hp / Math.max(1, p.maxHP)) * 100)));
    const sprite = inferSpriteKey(p);
    const movesHtml = (p.moves && p.moves.length > 0)
      ? p.moves.map((m) => `<span class="move-chip">${m.namaMove} (${m.power})</span>`).join("")
      : `<span class="move-chip">Belum ada move</span>`;

    return `
      <article class="poke-card ${p.slot === 1 ? "lead" : ""}">
        <div class="poke-card-top">
          <div class="poke-thumb">${renderCreatureVisual(sprite, p.namaPokemon)}</div>
          <div class="poke-meta">
            <h4>Slot ${p.slot} · #${p.idPokemon} ${p.namaPokemon}</h4>
            <div class="poke-sub">${p.tipe} · Lv.${p.level} · HP ${p.hp}/${p.maxHP}</div>
            <div class="hp-bar-bg"><div class="hp-bar-fill" style="width:${pct}%"></div></div>
          </div>
        </div>
        <div class="move-chips">${movesHtml}</div>
        <div class="card-actions">
          ${p.slot !== 1 ? `<button class="btn-secondary" onclick="makeLead(${p.slot})">Set Lead</button>` : ""}
          <button class="btn-secondary" onclick="openMovesFor(${p.slot})">Moves (${p.jmlMove}/4)</button>
          <button class="btn-ghost" onclick="depositToBox(${p.slot})">Ke PC Box</button>
          <button class="btn-danger" onclick="deletePokemon(${p.slot})">Release</button>
        </div>
      </article>
    `;
  }).join("");
}

function renderSelectors() {
  const s1 = document.getElementById("swapSlot1");
  const s2 = document.getElementById("swapSlot2");
  const mSel = document.getElementById("movesPokemonSelect");
  const prevMovesSlot = mSel.value;

  const options = gState.party.map(
    (p) => `<option value="${p.slot}">Slot ${p.slot}: #${p.idPokemon} ${p.namaPokemon} (Lv.${p.level})</option>`
  ).join("");

  s1.innerHTML = options;
  s2.innerHTML = options;
  if (gState.party.length >= 2) s2.selectedIndex = 1;

  mSel.innerHTML = options;
  if (prevMovesSlot && gState.party.some((p) => String(p.slot) === prevMovesSlot)) {
    mSel.value = prevMovesSlot;
  }
}

function renderMovesTab() {
  const mSel = document.getElementById("movesPokemonSelect");
  const listEl = document.getElementById("movesList");
  const slot = parseInt(mSel.value, 10);
  const poke = gState.party.find((p) => p.slot === slot);

  if (!poke) {
    listEl.innerHTML = "<p>Party masih kosong.</p>";
    return;
  }
  if (!poke.moves || poke.moves.length === 0) {
    listEl.innerHTML = `<p>${poke.namaPokemon} belum mempelajari move apa pun (0/4).</p>`;
    return;
  }
  listEl.innerHTML = poke.moves.map((m) => `
    <div class="move-item">
      <div>
        <strong>#${m.idMove} ${m.namaMove}</strong>
        <div style="font-size:12px;color:#94a3b8;">${m.tipeMove} · Power ${m.power} · PP ${m.pp}</div>
      </div>
      <button class="btn-danger" onclick="removeMove(${poke.slot}, ${m.idMove})">Hapus</button>
    </div>
  `).join("");
}

function renderPcBox() {
  const grid = document.getElementById("pcBoxGrid");
  if (!gState.pcbox || gState.pcbox.length === 0) {
    grid.innerHTML = `<div class="poke-card">PC Box saat ini kosong.</div>`;
    return;
  }
  grid.innerHTML = gState.pcbox.map((p) => `
    <article class="poke-card">
      <div class="poke-card-top">
        <div class="poke-thumb">${renderCreatureVisual(inferSpriteKey(p), p.namaPokemon)}</div>
        <div class="poke-meta">
          <h4>Box #${p.slot} · #${p.idPokemon} ${p.namaPokemon}</h4>
          <div class="poke-sub">${p.tipe} · Lv.${p.level} · HP ${p.hp}/${p.maxHP}</div>
          <div style="font-size:12px;color:#94a3b8;">Moves: ${p.jmlMove}/4</div>
        </div>
      </div>
      <div class="card-actions">
        <button class="btn-primary" onclick="withdrawFromBox(${p.slot})">Ambil ke Party (Withdraw)</button>
      </div>
    </article>
  `).join("");
}

function applyState(state, displayToast = false) {
  gState = state;
  document.getElementById("badgeParty").textContent = `Party: ${state.partyCount}/${state.maxParty}`;
  document.getElementById("badgePcBox").textContent = `PC Box: ${state.pcBoxCount}`;
  renderLobbyLead();
  renderSelectors();
  renderPartyList();
  renderMovesTab();
  renderPcBox();
  if (displayToast && state.message) {
    showToast(state.message, state.ok);
  }
}

async function refreshState() {
  const state = await apiGet("/api/state");
  applyState(state, false);
}

// ============================================================================
// ACTIONS
// ============================================================================
window.makeLead = async function(slot) {
  const state = await apiPost("/api/party/swap", { slot1: slot, slot2: 1 });
  applyState(state, true);
};

window.deletePokemon = async function(slot) {
  const state = await apiPost("/api/party/delete", { slot });
  applyState(state, true);
};

window.depositToBox = async function(slot) {
  const state = await apiPost("/api/pcbox/deposit", { slot });
  applyState(state, true);
};

window.withdrawFromBox = async function(index) {
  const state = await apiPost("/api/pcbox/withdraw", { index });
  applyState(state, true);
};

window.openMovesFor = function(slot) {
  switchTab("moves");
  document.getElementById("movesPokemonSelect").value = String(slot);
  renderMovesTab();
};

window.removeMove = async function(slot, idMove) {
  const state = await apiPost("/api/moves/delete", { slot, idMove });
  applyState(state, true);
};

// ============================================================================
// CHARACTER PREVIEW SAAT TAMBAH POKEMON
// ============================================================================
function updateAddPreview() {
  const spriteKey = document.getElementById("addSprite").value;
  const id = document.getElementById("addId").value || "?";
  const nama = document.getElementById("addNama").value.trim() || "Pokemon Baru";
  const tipe = document.getElementById("addTipe").value.trim() || "Normal";
  const lvl = document.getElementById("addLevel").value || "1";

  document.getElementById("addPreviewSprite").innerHTML = renderCreatureVisual(spriteKey, nama);
  document.getElementById("previewName").textContent = nama;
  document.getElementById("previewDetails").textContent = `#${id} · Lv.${lvl} · ${tipe}`;

  document.querySelectorAll(".sprite-tile").forEach((tile) => {
    tile.classList.toggle("selected", tile.dataset.key === spriteKey);
  });
}

function initSpriteGrid() {
  const grid = document.getElementById("spriteQuickGrid");
  grid.innerHTML = SPRITE_KEYS.map((s) => `
    <button type="button" class="sprite-tile" data-key="${s.key}" title="${s.label}">
      ${renderCreatureVisual(s.key, s.label)}
    </button>
  `).join("");

  grid.querySelectorAll(".sprite-tile").forEach((tile) => {
    tile.addEventListener("click", () => {
      document.getElementById("addSprite").value = tile.dataset.key;
      updateAddPreview();
    });
  });

  ["addSprite", "addId", "addNama", "addTipe", "addLevel"].forEach((id) => {
    document.getElementById(id).addEventListener("input", updateAddPreview);
    document.getElementById(id).addEventListener("change", updateAddPreview);
  });
  updateAddPreview();
}

// ============================================================================
// MODAL & EVENT WIRING
// ============================================================================
function switchTab(tabName) {
  document.querySelectorAll(".tab-btn").forEach((b) => b.classList.toggle("active", b.dataset.tab === tabName));
  document.querySelectorAll(".tab-content").forEach((c) => c.classList.toggle("active", c.id === "tab-" + tabName));
}

document.getElementById("btnOpenManagement").addEventListener("click", () => {
  tryStartBgm();
  document.getElementById("mgmtModal").classList.remove("hidden");
  refreshState();
});

document.getElementById("btnCloseManagement").addEventListener("click", () => {
  document.getElementById("mgmtModal").classList.add("hidden");
});

document.querySelectorAll(".tab-btn").forEach((btn) => {
  btn.addEventListener("click", () => switchTab(btn.dataset.tab));
});

document.getElementById("btnSwap").addEventListener("click", async () => {
  const slot1 = document.getElementById("swapSlot1").value;
  const slot2 = document.getElementById("swapSlot2").value;
  const state = await apiPost("/api/party/swap", { slot1, slot2 });
  applyState(state, true);
});

document.getElementById("btnSortDesc").addEventListener("click", async () => {
  const state = await apiPost("/api/party/sort", { order: "desc" });
  applyState(state, true);
});

document.getElementById("btnSortAsc").addEventListener("click", async () => {
  const state = await apiPost("/api/party/sort", { order: "asc" });
  applyState(state, true);
});

document.getElementById("btnSearch").addEventListener("click", async () => {
  const q = document.getElementById("searchInput").value.trim();
  const res = await apiGet("/api/search?q=" + encodeURIComponent(q));
  renderPartyList(res.results);
});

document.getElementById("btnResetSearch").addEventListener("click", () => {
  document.getElementById("searchInput").value = "";
  renderPartyList();
});

document.getElementById("movesPokemonSelect").addEventListener("change", renderMovesTab);

document.getElementById("addPokemonForm").addEventListener("submit", async (e) => {
  e.preventDefault();
  const params = {
    id: document.getElementById("addId").value,
    nama: document.getElementById("addNama").value.trim(),
    tipe: document.getElementById("addTipe").value.trim(),
    level: document.getElementById("addLevel").value,
    maxHP: document.getElementById("addMaxHp").value,
    hp: document.getElementById("addHp").value,
    pos: document.getElementById("addPos").value,
    sprite: document.getElementById("addSprite").value,
    moveId: document.getElementById("addMoveId").value,
    moveNama: document.getElementById("addMoveNama").value.trim(),
    moveTipe: document.getElementById("addMoveTipe").value.trim(),
    movePower: document.getElementById("addMovePower").value,
    movePP: document.getElementById("addMovePP").value,
    toBox: "0"
  };

  const state = await apiPost("/api/party/add", params);
  if (state.full) {
    pendingAddParams = params;
    document.getElementById("fullConfirmModal").classList.remove("hidden");
    return;
  }
  applyState(state, true);
  if (state.ok) {
    document.getElementById("addNama").value = "";
    document.getElementById("addId").value = String(parseInt(params.id, 10) + 1);
    updateAddPreview();
    switchTab("party");
  }
});

document.getElementById("btnConfirmToBox").addEventListener("click", async () => {
  document.getElementById("fullConfirmModal").classList.add("hidden");
  if (!pendingAddParams) return;
  pendingAddParams.toBox = "1";
  const state = await apiPost("/api/party/add", pendingAddParams);
  pendingAddParams = null;
  applyState(state, true);
  if (state.ok) switchTab("pcbox");
});

document.getElementById("btnCancelToBox").addEventListener("click", () => {
  pendingAddParams = null;
  document.getElementById("fullConfirmModal").classList.add("hidden");
});

document.getElementById("addMoveForm").addEventListener("submit", async (e) => {
  e.preventDefault();
  const slot = document.getElementById("movesPokemonSelect").value;
  const state = await apiPost("/api/moves/add", {
    slot,
    idMove: document.getElementById("mId").value,
    namaMove: document.getElementById("mNama").value.trim(),
    tipeMove: document.getElementById("mTipe").value.trim(),
    power: document.getElementById("mPower").value,
    pp: document.getElementById("mPP").value
  });
  applyState(state, true);
  if (state.ok) {
    document.getElementById("mNama").value = "";
  }
});

// ============================================================================
// LOADING SCREEN: LUKISAN TAMAN CERAH BEBAS HAK CIPTA + PROGRESS -> TOMBOL START
// ============================================================================
function drawScenicParkCanvas() {
  const canvas = document.getElementById("loadingScenicCanvas");
  if (!canvas) return;
  const w = (canvas.width = window.innerWidth);
  const h = (canvas.height = window.innerHeight);
  const ctx = canvas.getContext("2d");

  // 1. Langit biru cerah
  const skyGrad = ctx.createLinearGradient(0, 0, 0, h * 0.56);
  skyGrad.addColorStop(0, "#38bdf8");
  skyGrad.addColorStop(0.55, "#7dd3fc");
  skyGrad.addColorStop(1, "#e0f2fe");
  ctx.fillStyle = skyGrad;
  ctx.fillRect(0, 0, w, h * 0.6);

  // Awan lembut
  ctx.fillStyle = "rgba(255,255,255,0.75)";
  [[0.18, 0.14, 90], [0.48, 0.1, 110], [0.76, 0.18, 85]].forEach(([rx, ry, r]) => {
    ctx.beginPath();
    ctx.arc(w * rx, h * ry, r * 0.5, 0, Math.PI * 2);
    ctx.arc(w * rx + r * 0.45, h * ry - 10, r * 0.6, 0, Math.PI * 2);
    ctx.arc(w * rx + r * 0.95, h * ry + 4, r * 0.45, 0, Math.PI * 2);
    ctx.fill();
  });

  // 2. Siluet pepohonan taman di kejauhan
  const treeColors = ["#15803d", "#166534", "#22c55e", "#4d7c0f"];
  for (let i = 0; i < 18; i++) {
    const tx = (w / 17) * i;
    const tr = 75 + (i % 3) * 35;
    const ty = h * 0.45 - (i % 2) * 20;
    ctx.fillStyle = treeColors[i % treeColors.length];
    ctx.beginPath();
    ctx.arc(tx, ty, tr, 0, Math.PI * 2);
    ctx.fill();
  }

  // 3. Danau biru berkilau + air mancur di kiri-tengah
  const lakeGrad = ctx.createLinearGradient(0, h * 0.46, 0, h * 0.7);
  lakeGrad.addColorStop(0, "#0284c7");
  lakeGrad.addColorStop(1, "#38bdf8");
  ctx.fillStyle = lakeGrad;
  ctx.beginPath();
  ctx.ellipse(w * 0.34, h * 0.56, w * 0.34, h * 0.13, 0, 0, Math.PI * 2);
  ctx.fill();

  // Air mancur
  ctx.fillStyle = "rgba(255, 255, 255, 0.78)";
  ctx.beginPath();
  ctx.moveTo(w * 0.28, h * 0.53);
  ctx.quadraticCurveTo(w * 0.24, h * 0.37, w * 0.21, h * 0.53);
  ctx.quadraticCurveTo(w * 0.28, h * 0.34, w * 0.35, h * 0.53);
  ctx.fill();

  // 4. Padang rumput hijau cerah
  const grassGrad = ctx.createLinearGradient(0, h * 0.54, 0, h);
  grassGrad.addColorStop(0, "#4ade80");
  grassGrad.addColorStop(0.45, "#22c55e");
  grassGrad.addColorStop(1, "#15803d");
  ctx.fillStyle = grassGrad;
  ctx.beginPath();
  ctx.moveTo(0, h * 0.6);
  ctx.quadraticCurveTo(w * 0.45, h * 0.51, w, h * 0.58);
  ctx.lineTo(w, h);
  ctx.lineTo(0, h);
  ctx.closePath();
  ctx.fill();

  // 5. Taman bunga tulip warna-warni di bagian depan kiri & kanan
  const flowerPalette = ["#ef4444", "#facc15", "#fb923c", "#f472b6", "#ffffff"];
  for (let i = 0; i < 240; i++) {
    const fx = (i / 240) * w * 0.55;
    const fy = h * 0.72 + ((i * 37) % 100) * (h * 0.0026);
    ctx.fillStyle = flowerPalette[i % flowerPalette.length];
    ctx.beginPath();
    ctx.arc(fx, fy, 4 + (i % 3), 0, Math.PI * 2);
    ctx.fill();
  }
}

function initLoadingScreen() {
  drawScenicParkCanvas();
  window.addEventListener("resize", drawScenicParkCanvas);

  const fillEl = document.getElementById("loadingProgressFill");
  const pctEl = document.getElementById("loadingPercentText");
  const statusEl = document.getElementById("loadingStatusText");
  const barBox = document.getElementById("loadingBarBox");
  const btnStart = document.getElementById("btnStartGame");
  const screenEl = document.getElementById("loadingScreen");

  let progress = 0;
  const timer = setInterval(() => {
    progress = Math.min(100, progress + 4);
    fillEl.style.width = progress + "%";
    pctEl.textContent = progress + "%";
    if (progress >= 40 && progress < 80) {
      statusEl.textContent = "Menyiapkan Karakter & Party...";
    } else if (progress >= 80 && progress < 100) {
      statusEl.textContent = "Menghubungkan ke Arena Lobby...";
    }
    if (progress >= 100) {
      clearInterval(timer);
      setTimeout(() => {
        barBox.classList.add("hidden");
        btnStart.classList.remove("hidden");
      }, 220);
    }
  }, 55);

  btnStart.addEventListener("click", () => {
    tryStartBgm();
    screenEl.classList.add("fade-out");
    setTimeout(() => {
      screenEl.classList.add("hidden");
    }, 560);
  });
}

// Init
initLoadingScreen();
initSpriteGrid();
refreshState();
