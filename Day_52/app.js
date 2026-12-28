const STORAGE_KEY = "cse_100_days_log_v1";

const form = document.getElementById("topic-form");
const subjectEl = document.getElementById("subject");
const topicEl = document.getElementById("topic");
const listEl = document.getElementById("topic-list");
const statsEl = document.getElementById("stats");
const statusEl = document.getElementById("status-msg");
const clearBtn = document.getElementById("clear-all");

function loadEntries() {
  try {
    const raw = localStorage.getItem(STORAGE_KEY);
    const parsed = raw ? JSON.parse(raw) : [];
    return Array.isArray(parsed) ? parsed : [];
  } catch {
    return [];
  }
}

function saveEntries(entries) {
  localStorage.setItem(STORAGE_KEY, JSON.stringify(entries));
}

function setStatus(message) {
  statusEl.textContent = message;
}

function render() {
  const entries = loadEntries();
  listEl.innerHTML = "";

  if (entries.length === 0) {
    const empty = document.createElement("li");
    empty.className = "topic-item";
    empty.textContent = "No topics logged yet. Add one on the left.";
    listEl.appendChild(empty);
  } else {
    entries.forEach((entry) => {
      const li = document.createElement("li");
      li.className = `topic-item${entry.done ? " done" : ""}`;
      li.dataset.id = entry.id;

      const meta = document.createElement("div");
      meta.className = "topic-meta";

      const subj = document.createElement("span");
      subj.className = "topic-subject";
      subj.textContent = entry.subject;

      const title = document.createElement("span");
      title.className = "topic-title";
      title.textContent = entry.topic;

      meta.append(subj, title);

      const actions = document.createElement("div");
      actions.className = "item-actions";

      const toggleBtn = document.createElement("button");
      toggleBtn.type = "button";
      toggleBtn.className = "small-btn";
      toggleBtn.dataset.action = "toggle";
      toggleBtn.textContent = entry.done ? "Undo" : "Done";

      const deleteBtn = document.createElement("button");
      deleteBtn.type = "button";
      deleteBtn.className = "small-btn";
      deleteBtn.dataset.action = "delete";
      deleteBtn.textContent = "Delete";

      actions.append(toggleBtn, deleteBtn);
      li.append(meta, actions);
      listEl.appendChild(li);
    });
  }

  const doneCount = entries.filter((e) => e.done).length;
  statsEl.textContent = `${doneCount} / ${entries.length} done`;
}

form.addEventListener("submit", (event) => {
  event.preventDefault();
  const topic = topicEl.value.trim();
  if (!topic) {
    setStatus("Topic empty nahi hona chahiye.");
    topicEl.focus();
    return;
  }

  const entries = loadEntries();
  entries.unshift({
    id: crypto.randomUUID ? crypto.randomUUID() : String(Date.now()),
    subject: subjectEl.value,
    topic,
    done: false,
  });

  saveEntries(entries);
  topicEl.value = "";
  setStatus("Saved to localStorage.");
  render();
});

listEl.addEventListener("click", (event) => {
  const button = event.target.closest("button[data-action]");
  if (!button) return;

  const item = button.closest(".topic-item");
  const id = item?.dataset.id;
  if (!id) return;

  const action = button.dataset.action;
  let entries = loadEntries();

  if (action === "toggle") {
    entries = entries.map((e) => (e.id === id ? { ...e, done: !e.done } : e));
    setStatus("Status updated.");
  } else if (action === "delete") {
    entries = entries.filter((e) => e.id !== id);
    setStatus("Entry removed.");
  }

  saveEntries(entries);
  render();
});

clearBtn.addEventListener("click", () => {
  localStorage.removeItem(STORAGE_KEY);
  setStatus("Cleared localStorage.");
  render();
});

render();
