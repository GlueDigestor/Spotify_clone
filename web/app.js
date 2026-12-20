const $ = (sel) => document.querySelector(sel);
const $$ = (sel) => document.querySelectorAll(sel);

const COVER_GRADIENTS = [
  "linear-gradient(135deg, #1db954, #134e5e)",
  "linear-gradient(135deg, #8e2de2, #4a00e0)",
  "linear-gradient(135deg, #f953c6, #b91d73)",
  "linear-gradient(135deg, #00b4db, #0083b0)",
  "linear-gradient(135deg, #f7971e, #ffd200)",
  "linear-gradient(135deg, #11998e, #38ef7d)",
  "linear-gradient(135deg, #ee0979, #ff6a00)"
];

let appState = null;
let toastTimer = null;

const coverStyle = (id) => `background:${COVER_GRADIENTS[(id - 1) % COVER_GRADIENTS.length]}`;

const coverHtml = (id, sizeClass = "cover-xs") =>
  `<div class="cover-art ${sizeClass}" style="${coverStyle(id)}">♪<img src="covers/${id}.jpg" alt="" onerror="this.remove()" /></div>`;

function renderHeroCover(el, songs, fallbackClass, fallbackIcon) {
  if (!el) return;
  if (songs && songs.length >= 4) {
    el.className = "cover-art cover-lg cover-mosaic";
    el.innerHTML = songs.slice(0, 4).map((s) => `<img src="covers/${s.id}.jpg" alt="" />`).join("");
  } else if (songs && songs.length > 0) {
    el.className = `cover-art cover-lg ${fallbackClass}`;
    el.innerHTML = `${fallbackIcon}<img src="covers/${songs[0].id}.jpg" alt="" onerror="this.remove()" />`;
  } else {
    el.className = `cover-art cover-lg ${fallbackClass}`;
    el.textContent = fallbackIcon;
  }
}

const fmtTime = (sec) => {
  const s = Math.max(0, Math.floor(sec || 0));
  return `${Math.floor(s / 60)}:${String(s % 60).padStart(2, "0")}`;
};

const fmtPlays = (n) => Number(n || 0).toLocaleString();

const escapeHtml = (str) =>
  String(str)
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;");

function showToast(message, ok = true) {
  if (!message) return;
  const el = $("#toast");
  el.textContent = message;
  el.className = `toast show ${ok ? "ok" : "error"}`;
  clearTimeout(toastTimer);
  toastTimer = setTimeout(() => el.classList.remove("show"), 2500);
}

async function callCpp(action, ...args) {
  const res = await window.cppDispatch(action, ...args);
  if (res.state) {
    appState = res.state;
    renderAll();
  }
  if (res.message) showToast(res.message, res.ok);
  return res;
}

function renderSongTable(container, songs, emptyText, buttonsBuilder = null) {
  if (!songs || songs.length === 0) {
    container.innerHTML = `<div class="empty-msg">${emptyText}</div>`;
    return;
  }

  const activeId = appState?.lastPlayed?.id;
  const rows = songs.map((s, idx) => {
    const btns = buttonsBuilder
      ? buttonsBuilder(s)
          .map((b) => `<button class="btn ${b.cls || ""}" data-act="${b.act}" data-id="${s.id}">${b.label}</button>`)
          .join("")
      : "";
    const playingCls = s.id === activeId ? "playing" : "";
    return `
      <tr class="track-row ${playingCls}">
        <td class="idx-cell">
          <span class="idx-num">${idx + 1}</span>
          <button class="idx-play" data-act="play" data-id="${s.id}" title="Play">▶</button>
        </td>
        <td>
          <div class="song-cell">
            ${coverHtml(s.id, "cover-xs")}
            <div>
              <div class="song-title">${escapeHtml(s.title)}</div>
              <div class="song-artist">${escapeHtml(s.artist)}</div>
            </div>
          </div>
        </td>
        <td class="plays-cell">${fmtPlays(s.plays)}</td>
        <td class="actions-cell">${btns}</td>
      </tr>`;
  }).join("");

  container.innerHTML = `
    <table class="track-table">
      <thead><tr><th>#</th><th>Title</th><th>Plays</th><th></th></tr></thead>
      <tbody>${rows}</tbody>
    </table>`;
}

function renderSidebarPlaylists() {
  const box = $("#sidebarPlaylists");
  const list = appState.playlists || [];
  $("#playlistsCountBadge").textContent = list.length;

  if (list.length === 0) {
    box.innerHTML = `<div class="empty-msg">No playlists yet</div>`;
    return;
  }

  box.innerHTML = list.map((p) => {
    const active = p.index === appState.activePlaylistIndex ? "active" : "";
    return `
      <div class="playlist-pill ${active}" data-select-pl="${p.index}">
        <div class="cover-art cover-sm cover-playlist">♫</div>
        <div>
          <div class="pill-title">${escapeHtml(p.name)}</div>
          <div class="pill-sub">${p.count} songs</div>
        </div>
      </div>`;
  }).join("");
}

function renderSearchHistory() {
  const box = $("#historyList");
  const items = appState.searchHistory || [];
  if (items.length === 0) {
    box.innerHTML = `<div class="empty-msg">Search history is empty</div>`;
    return;
  }
  box.innerHTML = `<div class="history-list">` +
    items.map((q) => `<div class="history-item" data-replay-search="${escapeHtml(q)}">${escapeHtml(q)}</div>`).join("") +
    `</div>`;
}

function renderLibraryGrid(container, songs, favIds) {
  if (!songs || songs.length === 0) {
    container.innerHTML = `<div class="empty-msg">No songs in library</div>`;
    return;
  }

  const activeId = appState?.lastPlayed?.id;
  const cards = songs.map((s) => {
    const isFav = favIds.has(s.id);
    const playingCls = s.id === activeId ? "playing" : "";
    return `
      <div class="song-card ${playingCls}">
        <button class="card-cover-btn" data-act="play" data-id="${s.id}" title="Play ${escapeHtml(s.title)}">
          ${coverHtml(s.id, "cover-card")}
          <span class="card-play-overlay">▶</span>
        </button>
        <div class="song-card-meta">
          <div class="song-title">${escapeHtml(s.title)}</div>
          <div class="song-artist">${escapeHtml(s.artist)}</div>
          <div class="song-card-plays">${fmtPlays(s.plays)} plays</div>
        </div>
        <div class="song-card-actions">
          <button class="btn btn-ghost ${isFav ? "btn-fav-active" : ""}" data-act="${isFav ? "unfav" : "fav"}" data-id="${s.id}">${isFav ? "♥" : "♡"}</button>
          <button class="btn btn-ghost" data-act="add" data-id="${s.id}">+ Playlist</button>
        </div>
      </div>`;
  }).join("");

  container.innerHTML = `<div class="library-grid">${cards}</div>`;
}

function renderAll() {
  if (!appState) return;

  const user = appState.username || "Guest";
  $("#userAvatar").textContent = user.charAt(0).toUpperCase();
  if (appState.username && document.activeElement !== $("#usernameInput")) {
    $("#usernameInput").value = appState.username;
  }

  const favIds = new Set((appState.favorites || []).map((f) => f.id));

  $("#libraryCountText").textContent = appState.library.length;
  renderHeroCover($("#libraryHeroCover"), appState.library, "cover-library", "♪");
  renderLibraryGrid($("#libraryList"), appState.library, favIds);

  renderSidebarPlaylists();
  $("#playlistTitle").textContent = appState.activePlaylistName || "No Playlist Selected";
  $("#playlistCountText").textContent = appState.playlist.length;
  renderHeroCover($("#playlistHeroCover"), appState.playlist, "cover-playlist", "♫");
  const plEmpty = appState.activePlaylistIndex >= 0 ? "Your playlist is empty" : "Create or select a playlist from the sidebar";
  renderSongTable($("#playlistList"), appState.playlist, plEmpty, () => [
    { label: "Remove", act: "delete", cls: "btn-danger" }
  ]);

  $("#favCountText").textContent = appState.favorites.length;
  renderSongTable($("#favoritesList"), appState.favorites, "Your Favorites list is empty", () => [
    { label: "Remove", act: "unfav", cls: "btn-danger" }
  ]);

  renderSongTable($("#recentList"), appState.recentlyPlayed, "No song played yet");
  renderSearchHistory();

  // Bottom player bar
  if (appState.lastPlayed) {
    $("#nowPlayingTitle").textContent = appState.lastPlayed.title;
    $("#nowPlayingArtist").textContent = `${appState.lastPlayed.artist} • ${fmtPlays(appState.lastPlayed.plays)} plays`;
    $("#npCover").setAttribute("style", coverStyle(appState.lastPlayed.id));
    $("#npCover").innerHTML = `♪<img src="covers/${appState.lastPlayed.id}.jpg" alt="" onerror="this.remove()" />`;
  }

  const audio = appState.audio || {};
  $("#barPlayBtn").textContent = audio.loaded && !audio.paused ? "❚❚" : "▶";
  $("#barShuffleBtn").classList.toggle("active", Boolean(appState.shuffleMode));
  $("#elapsedTime").textContent = fmtTime(audio.cursorSec);
  $("#totalTime").textContent = fmtTime(audio.lengthSec);
  const pct = audio.lengthSec > 0 ? Math.min(100, (audio.cursorSec / audio.lengthSec) * 100) : 0;
  $("#progressFill").style.width = `${pct}%`;
}

async function refreshPlaylistDuration() {
  const res = await window.cppDispatch("getDuration");
  const sec = Number(res.data || 0);
  $("#playlistDurationText").textContent = `${Math.floor(sec / 60)}m ${sec % 60}s`;
}

function switchTab(tabName) {
  const titles = { library: "Song Library", playlist: "Your Playlists", favorites: "Liked Songs", search: "Search", activity: "Activity & Sort" };
  $("#topbarContext").textContent = titles[tabName] || "Cooked by EUI";
  $$(".nav-btn").forEach((b) => b.classList.toggle("active", b.dataset.tab === tabName));
  $$(".tab").forEach((t) => t.classList.toggle("active", t.id === `tab-${tabName}`));
  if (tabName === "activity") loadSorted("desc");
  if (tabName === "playlist") refreshPlaylistDuration();
}

// Single delegated click handler
document.addEventListener("click", async (e) => {
  const actBtn = e.target.closest("[data-act]");
  if (actBtn) {
    const id = Number(actBtn.dataset.id);
    const act = actBtn.dataset.act;
    const map = { play: "playSong", add: "addSong", delete: "deleteSong", fav: "addFavorite", unfav: "removeFavorite" };
    if (map[act]) {
      await callCpp(map[act], id);
      if (act === "add" || act === "delete") refreshPlaylistDuration();
    }
    return;
  }

  const plPill = e.target.closest("[data-select-pl]");
  if (plPill) {
    await callCpp("selectPlaylist", Number(plPill.dataset.selectPl));
    switchTab("playlist");
    return;
  }

  const histItem = e.target.closest("[data-replay-search]");
  if (histItem) {
    $("#searchInput").value = histItem.dataset.replaySearch;
    switchTab("search");
    runSearch();
  }
});

$$(".nav-btn").forEach((btn) => btn.addEventListener("click", () => switchTab(btn.dataset.tab)));

async function submitLogin() {
  const res = await callCpp("login", $("#usernameInput").value.trim());
  if (res.ok) refreshPlaylistDuration();
}

$("#loginBtn").addEventListener("click", submitLogin);
$("#usernameInput").addEventListener("keydown", (e) => { if (e.key === "Enter") submitLogin(); });

$("#quickCreateBtn").addEventListener("click", async () => {
  const name = $("#newPlaylistInput").value.trim();
  const res = await callCpp("createPlaylist", name, "0");
  if (res.ok) {
    $("#newPlaylistInput").value = "";
    switchTab("playlist");
  }
});

$("#createPlaylistBtn").addEventListener("click", () => callCpp("createPlaylist", $("#playlistNameInput").value.trim(), "0"));
$("#createAllBtn").addEventListener("click", async () => {
  await callCpp("createPlaylist", $("#playlistNameInput").value.trim(), "1");
  refreshPlaylistDuration();
});
$("#renamePlaylistBtn").addEventListener("click", () => {
  callCpp("renamePlaylist", appState.activePlaylistIndex, $("#playlistNameInput").value.trim());
});
$("#deletePlaylistBtn").addEventListener("click", () => callCpp("deletePlaylist", appState.activePlaylistIndex));
$("#removeDupBtn").addEventListener("click", async () => {
  await callCpp("removeDuplicates");
  refreshPlaylistDuration();
});
$("#resetOrderBtn").addEventListener("click", () => callCpp("getState"));

$("#playFirstLibraryBtn").addEventListener("click", () => {
  if (appState?.library?.length) callCpp("playSong", appState.library[0].id);
});
$("#playFirstPlaylistBtn").addEventListener("click", () => callCpp("playPlaylist"));
$("#playFirstFavBtn").addEventListener("click", () => {
  if (appState?.favorites?.length) callCpp("playSong", appState.favorites[0].id);
  else showToast("Your Favorites list is empty!", false);
});

$("#barPlayBtn").addEventListener("click", () => {
  if (!appState?.audio?.loaded && appState?.library?.length) {
    callCpp("playSong", appState.library[0].id);
    return;
  }
  callCpp("togglePause");
});
$("#barNextBtn").addEventListener("click", () => callCpp("nextSong"));
$("#barPrevBtn").addEventListener("click", () => callCpp("prevSong"));
$("#barShuffleBtn").addEventListener("click", () => {
  switchTab("playlist");
  callCpp("shuffle", "inorder");
});

$("#volumeSlider").addEventListener("input", (e) => {
  window.cppDispatch("setVolume", Number(e.target.value));
});

$$("[data-shuffle]").forEach((btn) => {
  btn.addEventListener("click", async () => {
    const res = await callCpp("shuffle", btn.dataset.shuffle);
    if (res.ok) {
      renderSongTable($("#playlistList"), res.data, "Your playlist is empty", () => [
        { label: "Remove", act: "delete", cls: "btn-danger" }
      ]);
    }
  });
});

async function runSearch(recordHistory = true) {
  const res = await callCpp("search", $("#searchInput").value.trim(), $("#searchMode").value, recordHistory ? "1" : "0");
  renderSongTable($("#searchResults"), res.data, "No matching songs found", () => [
    { label: "+ Playlist", act: "add", cls: "btn-ghost" }
  ]);
}
$("#searchBtn").addEventListener("click", () => runSearch(true));
$("#searchInput").addEventListener("keydown", (e) => { if (e.key === "Enter") runSearch(true); });

async function loadSorted(dir) {
  const res = await callCpp("sortPlays", dir);
  $("#sortTitle").textContent = dir === "desc" ? "Top Songs by Plays (Most to Least)" : "Top Songs by Plays (Least to Most)";
  renderSongTable($("#sortedList"), res.data, "No songs");
}
$$("[data-sort]").forEach((btn) => btn.addEventListener("click", () => loadSorted(btn.dataset.sort)));

// Poll playback cursor & auto-advance when a track finishes
setInterval(() => {
  if (appState?.audio?.loaded && !appState?.audio?.paused) {
    callCpp("tick");
  }
}, 1000);

window.addEventListener("DOMContentLoaded", async () => {
  await callCpp("getState");
  await runSearch(false);
});
