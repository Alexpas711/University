
'use strict';

const TEAMS = [
  {
    id: 'mercedes', name: 'Mercedes', pts: 262, rating: 100,
    color: '#00D2BE', ptsLabel: '262 ОЧК', logo: 'images/teams/mercedes.png',
    drivers: [
      { name: 'Kimi Antonelli', short: 'ANT', num: 12, nation: 'Italy', pts: 156 },
      { name: 'George Russell',  short: 'RUS', num: 63, nation: 'Great Britain', pts: 106 },
    ]
  },
  {
    id: 'ferrari', name: 'Ferrari', pts: 190, rating: 73,
    color: '#DC0000', ptsLabel: '190 ОЧК', logo: 'images/teams/ferrari.png',
    drivers: [
      { name: 'Lewis Hamilton', short: 'HAM', num: 44, nation: 'Great Britain', pts: 115 },
      { name: 'Charles Leclerc', short: 'LEC', num: 16, nation: 'Monaco', pts: 75 },
    ]
  },
  {
    id: 'mclaren', name: 'McLaren', pts: 141, rating: 54,
    color: '#FF8000', ptsLabel: '141 ОЧК', logo: 'images/teams/mclaren.png', logoBg: 'mclaren',
    drivers: [
      { name: 'Lando Norris', short: 'NOR', num: 4, nation: 'Great Britain', pts: 73 },
      { name: 'Oscar Piastri', short: 'PIA', num: 81, nation: 'Australia', pts: 68 },
    ]
  },
  {
    id: 'redbull', name: 'Red Bull', pts: 89, rating: 34,
    color: '#1E41FF', ptsLabel: '89 ОЧК', logo: 'images/teams/redbull.png',
    drivers: [
      { name: 'Max Verstappen', short: 'VER', num: 1, nation: 'Netherlands', pts: 55 },
      { name: 'Isack Hadjar', short: 'HAD', num: 6, nation: 'France', pts: 34 },
    ]
  },
  {
    id: 'alpine', name: 'Alpine', pts: 56, rating: 21,
    color: '#0090FF', ptsLabel: '56 ОЧК', logo: 'images/teams/alpine.png',
    drivers: [
      { name: 'Pierre Gasly', short: 'GAS', num: 10, nation: 'France', pts: 41 },
      { name: 'Franco Colapinto', short: 'COL', num: 43, nation: 'Argentina', pts: 15 },
    ]
  },
  {
    id: 'haas', name: 'Haas', pts: 23, rating: 9,
    color: '#B6BABD', ptsLabel: '23 ОЧК', logo: 'images/teams/haas.png',
    drivers: [
      { name: 'Oliver Bearman', short: 'BEA', num: 87, nation: 'Great Britain', pts: 18 },
      { name: 'Esteban Ocon', short: 'OCO', num: 31, nation: 'France', pts: 5 },
    ]
  },
  {
    id: 'racing-bulls', name: 'Racing Bulls', pts: 31, rating: 12,
    color: '#5E8FAA', ptsLabel: '31 ОЧК', logo: 'images/teams/racing-bulls.png',
    drivers: [
      { name: 'Liam Lawson', short: 'LAW', num: 30, nation: 'New Zealand', pts: 28 },
      { name: 'Arvid Lindblad', short: 'LIN', num: 41, nation: 'Great Britain', pts: 3 },
    ]
  },
  {
    id: 'aston', name: 'Aston Martin', pts: 14, rating: 5,
    color: '#006F62', ptsLabel: '14 ОЧК', logo: 'images/teams/aston.png', logoBg: 'aston',
    drivers: [
      { name: 'Fernando Alonso', short: 'ALO', num: 14, nation: 'Spain', pts: 10 },
      { name: 'Lance Stroll', short: 'STR', num: 18, nation: 'Canada', pts: 4 },
    ]
  },
  {
    id: 'williams', name: 'Williams', pts: 9, rating: 3,
    color: '#005AFF', ptsLabel: '9 ОЧК', logo: 'images/teams/williams.png',
    drivers: [
      { name: 'Carlos Sainz', short: 'SAI', num: 55, nation: 'Spain', pts: 9 },
      { name: 'Alexander Albon', short: 'ALB', num: 23, nation: 'Thailand', pts: 0 },
    ]
  },
  {
    id: 'audi', name: 'Audi', pts: 4, rating: 2,
    color: '#BB0000', ptsLabel: '4 ОЧК', logo: 'images/teams/audi.png',
    drivers: [
      { name: 'Nico Hulkenberg', short: 'HUL', num: 27, nation: 'Germany', pts: 4 },
      { name: 'Gabriel Bortoleto', short: 'BOR', num: 5, nation: 'Brazil', pts: 0 },
    ]
  },
  {
    id: 'cadillac', name: 'Cadillac', pts: 0, rating: 1,
    color: '#D4AF37', ptsLabel: '0 ОЧК', logo: 'images/teams/cadillac.png',
    drivers: [
      { name: 'Valtteri Bottas', short: 'BOT', num: 77, nation: 'Finland', pts: 0 },
      { name: 'Sergio Perez', short: 'PER', num: 11, nation: 'Mexico', pts: 0 },
    ]
  },
];

const TRACKS = [
  { id: 'monaco',      name: 'Монако',            country: 'Монте-Карло',   flag: '🇲🇨', laps: 78, circuit: 'Городская трасса' },
  { id: 'austria',     name: 'Red Bull Ring',     country: 'Австрия',       flag: '🇦🇹', laps: 71, circuit: 'Высокогорье' },
  { id: 'monza',       name: 'Монца',             country: 'Италия',        flag: '🇮🇹', laps: 53, circuit: 'Скоростная' },
  { id: 'spa',         name: 'Спа-Франкоршам',    country: 'Бельгия',       flag: '🇧🇪', laps: 44, circuit: 'Классика' },
  { id: 'silverstone', name: 'Сильверстоун',      country: 'Великобритания', flag: '🇬🇧', laps: 52, circuit: 'Скоростная' },
  { id: 'suzuka',      name: 'Сузука',            country: 'Япония',        flag: '🇯🇵', laps: 53, circuit: 'Техническая' },
  { id: 'interlagos',  name: 'Интерлагос',        country: 'Бразилия',      flag: '🇧🇷', laps: 71, circuit: 'Классика' },
];

const TYRE_RU = {
  soft: 'Мягкая', medium: 'Средняя', hard: 'Жёсткая',
  intermediate: 'Интермедиат', wet: 'Дождевые',
};
const TYRE_EN = {
  soft: 'Soft', medium: 'Medium', hard: 'Hard',
  intermediate: 'Intermediate', wet: 'Wet',
  мягкая: 'soft', средняя: 'medium', жёсткая: 'hard', жесткая: 'hard',
  интермедиат: 'intermediate', дождевые: 'wet',
};
const TYRE_BADGE = { soft: 'S', medium: 'M', hard: 'H', intermediate: 'I', wet: 'W' };
const TYRE_WEAR_RATES = { soft: 3.5, medium: 2.0, hard: 1.2, intermediate: 2.8, wet: 2.2 };
const WEATHER_RU = { Dry: 'Сухо', Overcast: 'Облачно', Rain: 'Дождь', Сухо: 'Сухо', Облачно: 'Облачно', Дождь: 'Дождь' };
const FUEL_RATES = { rich: 1.8, standard: 1.3, lean: 0.9 };

function tyreRu(key) {
  return TYRE_RU[key] || key;
}

function weatherRu(key) {
  return WEATHER_RU[key] || key;
}

function normalizeTyreKey(value) {
  const key = String(value).toLowerCase();
  return TYRE_EN[key] || (key in TYRE_RU ? key : null);
}

function getTyreWearRate() {
  return TYRE_WEAR_RATES[state.selectedTyre] ?? 2.0;
}

function getFuelRate() {
  return FUEL_RATES[state.engineMode] ?? 1.3;
}

function consumeResources(laps) {
  if (!laps || laps <= 0) return;
  state.tyreWear = Math.max(0, state.tyreWear - getTyreWearRate() * laps);
  state.fuel = Math.max(0, state.fuel - getFuelRate() * laps);
}

function pitDuration() {
  return state.selectedPit === 'fast' ? 2.0 : state.selectedPit === 'medium' ? 3.0 : 4.5;
}

function recordPitStop(tyreKey) {
  const tyre = tyreKey || state.selectedTyre;
  const last = state.pitStops[state.pitStops.length - 1];
  if (last && last.lap === state.lap && last.tyre === tyre) return;

  state.pitStops.push({
    lap: state.lap,
    tyre,
    duration: pitDuration(),
  });
  state.pitCount++;
  state.tyreWear = 100;
}

function parseDriverSituation(text) {
  const raw = String(text || '');
  const t = raw.toLowerCase();
  const result = { lap: null, pitStop: false, tyre: null };

  const lapPatterns = [
    /(?:круг|круга|круге|lap)\s*[№#:]?\s*(\d{1,3})/i,
    /(\d{1,3})\s*[-–]?(?:й|ый|ой|ом|ем|ого|му)?\s*круг(?:а|е|у)?/i,
    /(?:на|с)\s*(\d{1,3})\s*[-–]?(?:й|ом|ем|го)?\s*круг/i,
    /\bк\.?\s*(\d{1,3})\b/i,
    /\bl\.?\s*(\d{1,3})\b/i,
    /\bк\s*(\d{1,3})\b/i,
    /\blap\s*(\d{1,3})\b/i,
  ];
  for (const re of lapPatterns) {
    const m = raw.match(re);
    if (m) {
      const n = parseInt(m[1], 10);
      if (n >= 1 && n <= 200) {
        result.lap = n;
        break;
      }
    }
  }

  const pitMarkers = [
    'пит-стоп', 'питстоп', 'пит стоп', 'в бокс', 'в боксы', 'заехал в бокс',
    'заезжаю в бокс', 'сменил шины', 'сменили шины', 'поменяли шины', 'новые шины',
    'выехал из боксов', 'пит-лейн', 'из боксов', 'в боксе', 'на пит-стоп',
  ];
  const punctureMarkers = ['прокол', 'спустило', 'пробило', 'спустила'];

  if (pitMarkers.some(m => t.includes(m))) {
    result.pitStop = true;
  } else if (punctureMarkers.some(m => t.includes(m))) {
    result.pitStop = true;
  }

  if (/\b(soft|мягк)\w*/i.test(raw)) result.tyre = 'soft';
  else if (/\b(hard|жёстк|жестк)\w*/i.test(raw)) result.tyre = 'hard';
  else if (/\b(medium|средн)\w*/i.test(raw)) result.tyre = 'medium';
  else if (/\b(intermediate|inter|интермедиат)\w*/i.test(raw)) result.tyre = 'intermediate';
  else if (/\b(wet|дождев|полный дождь)\w*/i.test(raw)) result.tyre = 'wet';

  return result;
}

function applyDriverLap(targetLap) {
  const lap = Math.min(Math.max(1, targetLap), state.totalLaps);
  const delta = lap - state.lap;
  if (delta > 0) consumeResources(delta);
  else if (delta < 0) {
    // Круг указан явно — пересчитываем износ/топливо пропорционально пройденной дистанции
    const driven = lap - 1;
    state.tyreWear = Math.max(0, 100 - getTyreWearRate() * driven);
    state.fuel = Math.max(0, 100 - getFuelRate() * driven);
  }
  state.lap = lap;
}

function applyDriverMessageTelemetry(situation) {
  const parsed = parseDriverSituation(situation);
  if (parsed.lap != null) {
    applyDriverLap(parsed.lap);
  }
  if (parsed.pitStop) {
    const tyre = parsed.tyre || state.selectedTyre;
    recordPitStop(tyre);
    if (parsed.tyre) {
      state.selectedTyre = parsed.tyre;
      state.tyreName = tyreRu(parsed.tyre);
    }
  } else if (parsed.tyre) {
    state.selectedTyre = parsed.tyre;
    state.tyreName = tyreRu(parsed.tyre);
  }
  return parsed;
}

function syncEngineModeBtns() {
  document.querySelectorAll('.eng-btn').forEach(b => {
    b.classList.toggle('eng-btn--active', b.dataset.mode === state.engineMode);
  });
}

function resetRaceGameplay() {
  state.tyreWear = 100;
  state.fuel = 100;
  state.engineMode = 'standard';
  state.pitStops = [];
  state.pitCount = 0;
  syncEngineModeBtns();
}

const state = {
  selectedTeam: null,
  selectedDriver: null,
  selectedTrack: TRACKS.find(t => t.id === 'austria') || TRACKS[0],
  selectedTyre: 'medium',
  selectedPit: 'medium',
  startPos: 5,
  lap: 1,
  totalLaps: 78,
  tyreName: 'Средняя',
  gap: 4.2,
  fastestLap: '1:14.832',
  weather: 'Сухо',
  aiOnline: false,
  aiConfigured: false,
  conversationHistory: [],
  tyreWear: 100,
  tyreWearRate: null,
  fuel: 100,
  engineMode: 'standard',
  pitStops: [],
  pitCount: 0,
  driverStatedLap: null,
};

const $ = id => document.getElementById(id);

const setupPanel   = $('setup-panel');
const raceConsole  = $('race-console');
const setupForm    = $('setup-form');
const launchBtn    = $('launch-btn');
const resetBtn     = $('reset-btn');
const transmitBtn  = $('transmit-btn');
const radioInput   = $('radio-input');
const radioFeed    = $('radio-feed');
const loader       = $('loader');
const setupSummary = $('setup-summary');
const consoleInfo  = $('console-info');
const tickerText   = $('ticker-text');
const aiStatus     = $('ai-status');

function buildTeamGrid() {
  const grid = $('team-grid');
  grid.innerHTML = TEAMS.map(t => `
    <button type="button" class="team-row" data-team="${t.id}" style="--team-color:${t.color}">
      <span class="team-row__logo-wrap${t.logoBg ? ` team-row__logo-wrap--${t.logoBg}` : ''}">
        <img class="team-row__logo" src="${t.logo}" alt="" loading="lazy"/>
      </span>
      <span class="team-row__info">
        <span class="team-row__name">${t.name}</span>
        <span class="team-row__meta">${t.ptsLabel} · рейтинг ${t.rating}/100</span>
      </span>
      <span class="team-row__badge" style="color:${t.color}">${t.rating}</span>
    </button>
  `).join('');

  grid.querySelectorAll('.team-row').forEach(card => {
    card.addEventListener('click', () => {
      grid.querySelectorAll('.team-row').forEach(c => c.classList.remove('is-selected'));
      card.classList.add('is-selected');
      const team = TEAMS.find(t => t.id === card.dataset.team);
      state.selectedTeam = team;
      state.selectedDriver = null;
      buildDriverPicker(team);
      updateSummary();
    });
  });
}

function buildDriverPicker(team) {
  const picker = $('driver-picker');
  picker.innerHTML = team.drivers.map(d => `
    <button type="button" class="driver-row" data-short="${d.short}" style="--team-color:${team.color}">
      <span class="driver-row__num">${d.num}</span>
      <span class="driver-row__info">
        <span class="driver-row__name">${d.name}</span>
        <span class="driver-row__nation">${d.nation} · ${team.name}</span>
      </span>
      <span class="driver-row__pts">${d.pts} <small>ОЧК</small></span>
    </button>
  `).join('');

  picker.querySelectorAll('.driver-row').forEach(card => {
    card.addEventListener('click', () => {
      picker.querySelectorAll('.driver-row').forEach(c => c.classList.remove('is-selected'));
      card.classList.add('is-selected');
      state.selectedDriver = team.drivers.find(d => d.short === card.dataset.short);
      updateSummary();
    });
  });
}

function buildTrackGrid() {
  const grid = $('track-grid');
  grid.innerHTML = TRACKS.map(t => `
    <button type="button" class="track-row${t.id === state.selectedTrack.id ? ' is-selected' : ''}" data-track="${t.id}">
      <span class="track-row__flag">${t.flag}</span>
      <span class="track-row__info">
        <span class="track-row__name">${t.name}</span>
        <span class="track-row__sub">${t.country} · ${t.circuit}</span>
      </span>
      <span class="track-row__laps">${t.laps} круг.</span>
    </button>
  `).join('');

  grid.querySelectorAll('.track-row').forEach(card => {
    card.addEventListener('click', () => {
      grid.querySelectorAll('.track-row').forEach(c => c.classList.remove('is-selected'));
      card.classList.add('is-selected');
      state.selectedTrack = TRACKS.find(t => t.id === card.dataset.track);
      updateSummary();
    });
  });
}

function updateSummary() {
  const ok = state.selectedTeam && state.selectedDriver;
  const ready = isAiReady();
  launchBtn.disabled = !ok || !ready;
  if (!ready) {
    setupSummary.textContent = state.aiOnline
      ? 'Gemini не настроен — проверьте GEMINI_API_KEY в .env'
      : 'Запустите server.py для подключения Gemini';
    setupSummary.style.color = '#E8002D';
  } else if (ok) {
    setupSummary.textContent =
      `${state.selectedDriver.name} · ${state.selectedTeam.name} · ${state.selectedTrack.name} · Рейтинг ${state.selectedTeam.rating}/100`;
    setupSummary.style.color = state.selectedTeam.color;
  } else {
    setupSummary.textContent = 'Выберите команду и пилота для начала';
    setupSummary.style.color = '';
  }
  updateControls();
}

function isAiReady() {
  return state.aiOnline && state.aiConfigured;
}

function updateControls() {
  const ready = isAiReady();
  if (launchBtn) launchBtn.disabled = !state.selectedTeam || !state.selectedDriver || !ready;
  if (transmitBtn && !loader.classList.contains('is-loading')) {
    transmitBtn.disabled = !ready;
  }
}

function tyreBadge(tyre) {
  return TYRE_BADGE[tyre] || String(tyre).toUpperCase()[0];
}

// Sliders
$('asphalt-temp').addEventListener('input', e => { $('asphalt-val').textContent = e.target.value + '°C'; });
$('rain-prob').addEventListener('input', e => { $('rain-val').textContent = e.target.value + '%'; });
$('start-position-range').addEventListener('input', e => {
  state.startPos = parseInt(e.target.value, 10);
  $('pos-display').textContent = 'P' + state.startPos;
  $('start-position').value = state.startPos;
});

// Tyre buttons
document.querySelectorAll('.tyre-btn').forEach(btn => {
  btn.addEventListener('click', () => {
    document.querySelectorAll('.tyre-btn').forEach(b => b.classList.remove('tyre-btn--active'));
    btn.classList.add('tyre-btn--active');
    state.selectedTyre = btn.dataset.tyre;
    $('starting-tyre').value = btn.dataset.tyre;
  });
});

// Pit buttons
document.querySelectorAll('.pit-btn').forEach(btn => {
  btn.addEventListener('click', () => {
    document.querySelectorAll('.pit-btn').forEach(b => b.classList.remove('pit-btn--active'));
    btn.classList.add('pit-btn--active');
    state.selectedPit = btn.dataset.pit;
    $('pitstop-speed').value = btn.dataset.pit;
  });
});

// Header / hero launch
$('header-launch-btn').addEventListener('click', () => {
  document.getElementById('setup-panel').scrollIntoView({ behavior: 'smooth' });
});
$('hero-launch-btn').addEventListener('click', () => {
  document.getElementById('setup-panel').scrollIntoView({ behavior: 'smooth' });
});

function enterRaceMode() {
  document.body.classList.add('race-mode');
  setupPanel.style.display = 'none';
  raceConsole.classList.add('is-active');
  window.scrollTo({ top: 0, behavior: 'instant' });
}

function exitRaceMode() {
  document.body.classList.remove('race-mode');
  raceConsole.classList.remove('is-active');
  setupPanel.style.display = '';
  document.getElementById('setup-panel').scrollIntoView({ behavior: 'smooth' });
}
setupForm.addEventListener('submit', async e => {
  e.preventDefault();
  if (!state.selectedTeam || !state.selectedDriver) return;

  await checkAiHealth();
  if (!isAiReady()) {
    updateSummary();
    return;
  }

  const rain = parseInt($('rain-prob').value);
  state.lap        = 1;
  state.totalLaps  = state.selectedTrack.laps;
  state.tyreName   = tyreRu(state.selectedTyre);
  state.gap        = +(Math.random() * 5 + 1).toFixed(1);
  state.fastestLap = '1:14.832';
  state.weather    = rain > 60 ? 'Дождь' : rain > 30 ? 'Облачно' : 'Сухо';
  resetRaceGameplay();

  consoleInfo.textContent =
    `${state.selectedDriver.name} · ${state.selectedTeam.name} · ${state.selectedTrack.name}`;

  $('telem-team-color').style.background = state.selectedTeam.color;
  $('t-team').textContent   = state.selectedTeam.name;
  $('t-driver').textContent = state.selectedDriver.name;
  $('t-rating').textContent = state.selectedTeam.rating + ' / 100';

  state.conversationHistory = [];
  updateTelemetry();
  radioFeed.innerHTML = '';
  enterRaceMode();

  showLoader(true);
  await sendRaceEventToBackend(
    buildPayload('Старт гонки. Проведи краткий брифинг пилоту: стратегия, шины, погода и приоритеты на гонку.'),
    { isStart: true }
  );
});

function buildPayload(situation) {
  return {
    driver: state.selectedDriver,
    team: state.selectedTeam,
    track: state.selectedTrack,
    situation,
    lap: state.lap,
    total_laps: state.totalLaps,
    tyre: state.tyreName,
    gap: state.gap,
    weather: state.weather,
    car_rating: state.selectedTeam?.rating,
    start_position: state.startPos,
    asphalt_temp: parseInt($('asphalt-temp').value, 10),
    rain_prob: parseInt($('rain-prob').value, 10),
    pitstop_speed: state.selectedPit,
    history: state.conversationHistory.slice(-6),
    tyre_wear_pct: Math.round(state.tyreWear),
    fuel_pct: Math.round(state.fuel),
    engine_mode: state.engineMode,
    pit_count: state.pitCount,
    pit_history: state.pitStops.map(p => `К${p.lap}→${p.tyre}`).join(', ') || 'нет',
  };
}

$('reset-btn').addEventListener('click', () => {
  state.lap = 1;
  state.gap = 4.2;
  state.conversationHistory = [];
  resetRaceGameplay();
  radioInput.value = '';
  showLoader(false);
  exitRaceMode();
});

document.querySelectorAll('.chip').forEach(chip => {
  chip.addEventListener('click', () => {
    radioInput.value = chip.dataset.t;
    radioInput.focus();
  });
});

transmitBtn.addEventListener('click', handleTransmit);
radioInput.addEventListener('keydown', e => {
  if (e.key === 'Enter' && (e.ctrlKey || e.metaKey)) handleTransmit();
});

function handleTransmit() {
  const text = radioInput.value.trim();
  if (!text) return;
  if (!isAiReady()) {
    addEngMsg('ОШИБКА', {
      text: 'Gemini недоступен. Запустите server.py и проверьте GEMINI_API_KEY в .env.',
      decisions: [],
    });
    return;
  }
  applyDriverMessageTelemetry(text);
  const driverLap = parseDriverSituation(text).lap;
  state.driverStatedLap = driverLap;
  updateTelemetry();
  addDriverMsg(text);
  radioInput.value = '';
  showLoader(true);
  sendRaceEventToBackend(buildPayload(text));
}

const API_BASE = window.location.origin;

async function checkAiHealth() {
  try {
    const res = await fetch(`${API_BASE}/api/health`, { signal: AbortSignal.timeout(3000) });
    if (!res.ok) throw new Error('health check failed');
    const data = await res.json();
    state.aiOnline = true;
    state.aiConfigured = !!data.ai_configured;
    return data;
  } catch {
    state.aiOnline = false;
    state.aiConfigured = false;
    return null;
  } finally {
    updateAiStatus();
    updateSummary();
  }
}

function updateAiStatus() {
  if (!aiStatus) return;
  aiStatus.classList.remove('ai-status--live', 'ai-status--mock', 'ai-status--offline');
  if (isAiReady()) {
    aiStatus.textContent = 'GEMINI';
    aiStatus.classList.add('ai-status--live');
    aiStatus.title = 'Gemini подключён — все ответы онлайн';
  } else {
    aiStatus.textContent = 'НЕТ ИИ';
    aiStatus.classList.add('ai-status--offline');
    aiStatus.title = state.aiOnline
      ? 'Укажите GEMINI_API_KEY в .env и перезапустите server.py'
      : 'Запустите server.py: python server.py';
  }
  updateControls();
}

async function sendRaceEventToBackend(payload, { isStart = false } = {}) {
  try {
    const res = await fetch(`${API_BASE}/api/race-step`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify(payload),
    });

    const result = await res.json();

    if (!res.ok) {
      const hint = result.hint ? ` ${result.hint}` : '';
      throw new Error((result.error || `Ошибка сервера ${res.status}`) + hint);
    }

    showLoader(false);
    applyEngineerReply(result, payload.situation, isStart);
  } catch (err) {
    console.warn('Gemini unavailable:', err);
    showLoader(false);
    addEngMsg('ОШИБКА', {
      text: err.message || 'Не удалось получить ответ от Gemini.',
      decisions: isStart ? [
        'Превышен лимит API? Подождите 1–2 минуты и попробуйте снова',
        'Создайте новый ключ (AQ....) на aistudio.google.com/apikey',
        'В .env укажите GEMINI_API_KEY и перезапустите server.py',
      ] : (err.message?.includes('Cloudflare работает') || err.message?.includes('лимит') ? [
        'Подождите 1–2 минуты и отправьте снова',
        'Создайте новый ключ (AQ....) на aistudio.google.com/apikey',
        'Вставьте в .env → GEMINI_API_KEY и перезапустите server.py',
      ] : [
        'Проверьте, что server.py запущен',
        'Проверьте GEMINI_API_KEY в файле .env',
        'Перезапустите сервер и обновите страницу',
      ]),
    }, true);
  }
}

function applyEngineerReply(result, driverMessage, isStart = false) {
  if (isStart) {
    state.conversationHistory.push({ role: 'engineer', text: result.text });
  } else {
    state.conversationHistory.push(
      { role: 'driver', text: driverMessage },
      { role: 'engineer', text: result.text }
    );
  }
  addEngMsg(result.tag, result);
  applyTelemetryUpdate(result.telemetry_update, driverMessage);
  updateTelemetry();
}

function applyTelemetryUpdate(update, driverMessage = '') {
  const parsed = driverMessage ? parseDriverSituation(driverMessage) : null;
  const driverLap = parsed?.lap ?? state.driverStatedLap;

  if (!update) {
    if (driverLap == null) advanceTick(1);
    state.driverStatedLap = null;
    syncTicker();
    return;
  }

  if (driverLap != null) {
    applyDriverLap(driverLap);
  } else if (update.lap != null && !Number.isNaN(Number(update.lap))) {
    applyDriverLap(Number(update.lap));
  } else {
    const lapDelta = Number(update.lap_delta);
    if (!Number.isNaN(lapDelta) && lapDelta > 0) {
      state.lap = Math.min(state.lap + lapDelta, state.totalLaps);
      consumeResources(lapDelta);
    } else if (Number.isNaN(lapDelta)) {
      advanceTick(1);
    }
  }

  state.driverStatedLap = null;

  const gapDelta = Number(update.gap_delta);
  if (!Number.isNaN(gapDelta) && gapDelta !== 0) {
    state.gap = Math.max(0.1, +(state.gap + gapDelta).toFixed(1));
  }

  if (update.tyre) {
    const key = normalizeTyreKey(update.tyre);
    if (key) {
      recordPitStop(key);
      state.selectedTyre = key;
      state.tyreName = tyreRu(key);
    } else {
      state.tyreName = String(update.tyre);
      recordPitStop(state.selectedTyre);
    }
  }

  if (update.weather) {
    state.weather = weatherRu(update.weather);
  }

  syncTicker();
}

function syncTicker() {
  tickerText.textContent = `Круг ${state.lap} · Отставание +${state.gap}с · Шины ${state.tyreName}`;
}

function advanceTick(laps = 1) {
  state.lap = Math.min(state.lap + laps, state.totalLaps);
  consumeResources(laps);
  state.gap = Math.max(0.1, +(state.gap + (Math.random() * 1.8 - .9)).toFixed(1));
  syncTicker();
}

function updateTelemetry() {
  $('t-lap').textContent     = `${state.lap} / ${state.totalLaps}`;
  $('t-weather').textContent = state.weather;
  $('t-tyre').textContent    = state.tyreName;
  $('t-gap').textContent     = `+${state.gap}с`;
  $('t-fl').textContent      = state.fastestLap;

  const wear = state.tyreWear;
  const wearEl = $('t-wear');
  const wearFill = $('tyre-wear-fill');
  if (wearEl && wearFill) {
    wearEl.textContent = Math.round(wear) + '%';
    wearFill.style.width = wear + '%';
    wearFill.style.background = wear >= 70 ? '#00D2BE' : wear >= 40 ? '#FFD700' : '#E8002D';
  }

  const fuel = state.fuel;
  const fuelEl = $('t-fuel');
  const fuelFill = $('fuel-fill');
  if (fuelEl && fuelFill) {
    fuelEl.textContent = Math.round(fuel) + '%';
    fuelFill.style.width = fuel + '%';
    fuelFill.style.background = fuel >= 50 ? '#00D2BE' : fuel >= 25 ? '#FFD700' : '#E8002D';
  }

  const pitEl = $('t-pitstops');
  const history = $('pit-history');
  if (pitEl) pitEl.textContent = state.pitCount;
  if (history) {
    history.innerHTML = state.pitStops.slice(-3).reverse().map(p => `
      <div class="pit-history__item">
        <span class="pit-history__lap">К${p.lap}</span>
        <span class="pit-history__tyre pit-history__tyre--${p.tyre}">${tyreBadge(p.tyre)}</span>
        <span>${p.duration}с</span>
      </div>
    `).join('');
  }
}

function addDriverMsg(text) {
  const card = document.createElement('div');
  card.className = 'msg msg--driver';
  card.innerHTML = `
    <div class="msg__header">
      <span class="msg__tag">ПИЛОТ</span>
      <span class="msg__time">${ts()} · К${state.lap}</span>
    </div>
    <div class="msg__text">${esc(text)}</div>
  `;
  appendMsg(card);
}

function addEngMsg(tag, reply, isError = false) {
  const decsHtml = reply.decisions?.length
    ? `<div class="msg__decisions">
         <div class="msg__decisions-title">${isError ? 'Что делать' : 'Рекомендации инженера'}</div>
         <ul class="msg__decisions-list">
           ${reply.decisions.map(d => `<li>${esc(d)}</li>`).join('')}
         </ul>
       </div>` : '';

  const card = document.createElement('div');
  card.className = 'msg msg--engineer' + (isError ? ' msg--error' : '');
  card.innerHTML = `
    <div class="msg__header">
      <span class="msg__tag">${esc(tag)}</span>
      <span class="msg__time">${ts()} · К${state.lap}</span>
    </div>
    <div class="msg__text">${esc(reply.text)}</div>
    ${decsHtml}
  `;
  appendMsg(card);
}

function appendMsg(card) {
  if (radioFeed.querySelector('.radio-idle')) radioFeed.innerHTML = '';
  radioFeed.appendChild(card);
  radioFeed.scrollTo({ top: radioFeed.scrollHeight, behavior: 'smooth' });
}

function showLoader(on) {
  loader.classList.toggle('is-loading', on);
  transmitBtn.disabled = on || !isAiReady();
}

function ts() {
  const d = new Date();
  return [d.getHours(), d.getMinutes(), d.getSeconds()].map(n => String(n).padStart(2,'0')).join(':');
}
function esc(s) {
  return String(s)
    .replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;').replace(/"/g,'&quot;');
}

document.querySelectorAll('.eng-btn').forEach(btn => {
  btn.addEventListener('click', () => {
    document.querySelectorAll('.eng-btn').forEach(b => b.classList.remove('eng-btn--active'));
    btn.classList.add('eng-btn--active');
    state.engineMode = btn.dataset.mode;
  });
});

buildTeamGrid();
buildTrackGrid();
checkAiHealth();
window.addEventListener('focus', checkAiHealth);
