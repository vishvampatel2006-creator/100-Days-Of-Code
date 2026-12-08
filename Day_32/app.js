const STORAGE_KEY = "societa_day32_entries";
const API_URL = "https://jsonplaceholder.typicode.com/posts";

const titleInput = document.getElementById("entryTitle");
const amountInput = document.getElementById("entryAmount");
const typeSelect = document.getElementById("entryType");
const addBtn = document.getElementById("addBtn");
const syncBtn = document.getElementById("syncBtn");
const statusText = document.getElementById("status");
const entryList = document.getElementById("entryList");
const entryCount = document.getElementById("entryCount");

function loadFromLocal() {
  try {
    const raw = localStorage.getItem(STORAGE_KEY);
    return raw ? JSON.parse(raw) : [];
  } catch (err) {
    console.error("Corrupted JSON in localStorage:", err);
    return [];
  }
}

function saveToLocal(entries) {
  localStorage.setItem(STORAGE_KEY, JSON.stringify(entries));
}

function renderEntries(entries) {
  entryList.innerHTML = "";
  entryCount.textContent = entries.length;

  entries.forEach((item) => {
    const li = document.createElement("li");
    const badgeClass = item.synced ? "synced" : "pending";
    const badgeText = item.synced ? "Synced" : "Pending Sync";

    li.innerHTML = `
      <div>
        <strong>${item.title}</strong> — ₹${item.amount}
        <small style="color:#64748b;">(${item.type})</small>
      </div>
      <span class="badge ${badgeClass}">${badgeText}</span>
    `;
    entryList.appendChild(li);
  });
}

function handleAddEntry() {
  const title = titleInput.value.trim();
  const amount = Number(amountInput.value);
  const type = typeSelect.value;

  if (!title || amount <= 0) {
    statusText.textContent = "Status: Valid title aur amount enter karein.";
    return;
  }

  const newEntry = {
    id: `local_${Date.now()}`,
    title,
    amount,
    type,
    synced: false,
  };

  const currentEntries = loadFromLocal();
  currentEntries.unshift(newEntry);
  saveToLocal(currentEntries);
  renderEntries(currentEntries);

  titleInput.value = "";
  amountInput.value = "";
  statusText.textContent = "Status: Saved locally (Pending Cloud Sync).";
}

async function pushPendingEntries(entries) {
  for (const entry of entries) {
    if (!entry.synced) {
      const response = await fetch(API_URL, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify(entry),
      });

      if (!response.ok) {
        throw new Error(`Upload failed with HTTP ${response.status}`);
      }

      entry.synced = true;
    }
  }
  return entries;
}

async function fetchRemoteEntries() {
  const response = await fetch(`${API_URL}?_limit=3`);

  if (!response.ok) {
    throw new Error(`Fetch failed with HTTP ${response.status}`);
  }

  const rawData = await response.json();

  return rawData.map((post) => ({
    id: `cloud_${post.id}`,
    title: post.title.slice(0, 28),
    amount: post.id * 1000,
    type: post.id % 2 === 0 ? "Expense" : "Maintenance",
    synced: true,
  }));
}

async function syncWithCloud() {
  syncBtn.disabled = true;
  statusText.textContent = "Status: Syncing with cloud...";

  try {
    let localEntries = loadFromLocal();
    localEntries = await pushPendingEntries(localEntries);

    const remoteEntries = await fetchRemoteEntries();

    const entryMap = new Map();
    [...localEntries, ...remoteEntries].forEach((item) => {
      entryMap.set(item.id, item);
    });

    const mergedEntries = Array.from(entryMap.values());
    saveToLocal(mergedEntries);
    renderEntries(mergedEntries);

    statusText.textContent = `Status: Synced successfully at ${new Date().toLocaleTimeString()}`;
  } catch (error) {
    console.error("Sync Error:", error);
    statusText.textContent = `Status: Offline/Error (${error.message}). Local data safe hai.`;
  } finally {
    syncBtn.disabled = false;
  }
}

addBtn.addEventListener("click", handleAddEntry);
syncBtn.addEventListener("click", syncWithCloud);

renderEntries(loadFromLocal());