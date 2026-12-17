/* 1 */
class MediaContent {
    static #createdCount = 0;
    #isAvailable;
    constructor (id, name, duration, path, isAvailable = true) {
        if(name === "") {
            throw new Error("Пустая строка");
        }
        if(duration <= 0) {
            throw new Error("Время должно быть больше 0");
        }
        this.id = id;
        this.name = name;
        this.duration = duration;
        this.path = path;
        this.#isAvailable = isAvailable;
        MediaContent.#createdCount++;
    }
    get isAvailable() {
        return this.#isAvailable;
    }
    set isAvailable(value) {
        this.#isAvailable = value;
    }
    get formattedDuration() {
        const minutes = Math.floor(this.duration / 60);
        const seconds = Math.floor(this.duration % 60);
        if (seconds < 10) {
            return `${minutes}:0${seconds}`;
        }
        return `${minutes}:${seconds}`;
    }   
    getInfo() {
        return `${this.name} - ${this.formattedDuration}`;
    }
    static getCreatedCount() {
        return MediaContent.#createdCount;
    }
}
/* 2 */
class Track extends MediaContent {
    constructor(id, name, duration, path, artist, album, genre, isAvailable = true) {
        super(id, name, duration, path, isAvailable);
        this.artist = artist;
        this.album = album;
        this.genre = genre;
    }
     getInfo() {
        return `Композиция: ${this.name} - ${this.artist}, ${this.formattedDuration}`;
    }
}
class PodcastEpisode extends MediaContent {
    constructor(id, name, duration, path, author, podcastName, episodeNumber, isAvailable = true) {
        super(id, name, duration, path, isAvailable);
        this.author = author;
        this.podcastName = podcastName;
        this.episodeNumber = episodeNumber;
    }

    getInfo() {
        return `Подкаст: ${this.podcastName}, выпуск ${this.episodeNumber} — ${this.name}`;
    }
} 
/* 3 */
class Playlist {
    #items = [];
    constructor(id, title, description = "", access = "private") {
        this.id = id;
        this.title = title;
        this.description = description;
        this.access = access;
    }
    addItem(item) {
        if(!(item instanceof MediaContent)) {
            throw new TypeError("Ошибка ввода");
        }
        if(this.#items.includes(item)) {
            throw new TypeError("Ошибка ввода");
        }
        this.#items.push(item);
    }
    removeItem(id) {
        const numericId = Number(id);
        for (let i = 0; i < this.#items.length; i++) {
            if (this.#items[i].id === numericId) {
                this.#items.splice(i, 1);
                return true;
            }
        }
        return false;
    }
    findItem(id) {
        return this.#items.find(item => item.id === id);
    }
    hasItem(id) {
        for(const item of this.#items) {
            if(item.id === id) {
                return true;
            }
        }
        return false;
    }
    clear() {
        this.#items = [];
    }
    getTotalDuration() {
        return this.#items.reduce((sum, item) => sum + item.duration, 0);
    }
    get items() {
        return [...this.#items];
    }
    get itemsCount() {
        return this.#items.length;
    }
} 
function renderPlayer() {
    if (!player.currentItem) {
        playerNow.textContent = "Ничего не играет";
        return;
    }

    playerNow.textContent = player.currentItem.getInfo();
}
/* 4 */
class Player {
    #queue = [];
    #runningIndex = -1;
    #volume = 0;
    #status = "pause";
    #position = 0;
    #timer = null;
    get position() {
        return this.#position;
    }
    get currentItem() {
        return this.#queue[this.#runningIndex];
    }
    get status() {
        return this.#status;
    }
    get volume() {
        return this.#volume;
    }
    set volume(value) {
        if(!Number.isInteger(value) || value < 0 || value > 100) {
            throw new TypeError("Ошибка ввода");
        }
        this.#volume = value;
        console.log(`volume: ${this.#volume}`);
    }
    loadPlaylist(playlist, trackId = null) {
        const previousItem = this.currentItem;
        const previousPosition = this.#position;
        const wasPlaying = this.#status === "play";
        if (this.#timer !== null) {
            clearInterval(this.#timer);
            this.#timer = null;
        }
        this.#queue = playlist.items;
        if (this.#queue.length === 0) {
            this.#runningIndex = -1;
            this.#position = 0;
            this.#status = "pause";
            renderPlayer();
            return;
        }
        if (trackId !== null) {
            this.#runningIndex = this.#queue.findIndex(item => item.id === Number(trackId));
            if (this.#runningIndex === -1) {
                this.#runningIndex = 0;
            }
            this.#position = 0;
        } else {
            const newIndex = this.#queue.findIndex(item => previousItem && item.id === previousItem.id);
            if (newIndex !== -1) {
                this.#runningIndex = newIndex;
                this.#position = previousPosition;
            } else {
                this.#runningIndex = Math.min(Math.max(this.#runningIndex, 0),this.#queue.length - 1);
                this.#position = 0;
            }
        }
        this.#status = "pause";
        renderPlayer();
        if (wasPlaying && trackId === null) {
            this.play();
        }
    }
    play() {
        if (this.#queue.length === 0) {
            return;
        }
        if (!this.currentItem) {
            return;
        }
        this.#status = "play";
        console.log(this.currentItem.getInfo());
        if (this.#timer) {
            clearInterval(this.#timer);
        }
        this.#timer = setInterval(() => {
            this.#position++;
            console.log(this.#position);
            if (this.#position >= this.currentItem.duration) {
                this.next();
            }
        }, 1000);
        renderPlayer();
    }   
    pause() {
        this.#status = "pause";

        if (this.#timer) {
            clearInterval(this.#timer);
            this.#timer = null;
        }
        console.log("Воспроизведение приостановлено");
    }
    next() {
        if (this.#queue.length === 0) {
            return;
        }
        this.#runningIndex++;
        if (this.#runningIndex >= this.#queue.length) {
            this.#runningIndex = 0;
        }
        this.#position = 0;
        console.log(this.currentItem.getInfo());
        renderPlayer();
    }
    previous() {
        if (this.#queue.length === 0) {
            return;
        }
        this.#runningIndex--;
        if (this.#runningIndex < 0) {
            this.#runningIndex = this.#queue.length - 1;
        }
        this.#position = 0;
        console.log(this.currentItem.getInfo());
        renderPlayer();
    }
}
/* 5 */
const t11 = new Track(1, "Music1", 205, "music/1.mp3", "Artist1", "Album1", "Pop");
const t22 = new Track(2, "2Music", 242, "music/2.mp3", "Artist2", "Album2", "Rock");
const t33 = new Track(3, "2Music3", 183, "music/3.mp3", "Artist3", "Album3", "Jazz");
const t44 = new Track(4, "Music4", 204, "music/4.mp3", "Artist4", "Album4", "Pop");
const t55 = new Track(5, "Music5", 225, "music/5.mp3", "Artist5", "Album5", "Rock");
const ep11 = new PodcastEpisode(6, "Как работает браузер", 1800, "audio/12.mp3", "Author1", "Web Inside", 12);
const ep22 = new PodcastEpisode(7, "Что такое DOM", 1500, "audio/13.mp3", "Author1", "Web Inside", 13);
const pl1 = new Playlist(1, "Playlist1");
const pl2 = new Playlist(2, "Playlist2");
const player = new Player();
const playerNow = document.getElementById("player-now");
// 10.6
const volumeInput = document.getElementById("volume");
const volumeValue = document.getElementById("volume-value");
volumeInput.addEventListener("input", function() {
    const value = Number(volumeInput.value);
    if (Number.isInteger(value) && value >= 0 && value <= 100) {
        player.volume = value;
        volumeValue.textContent = value;
        saveState();
    }
});
console.log(t11 instanceof MediaContent);         
console.log(MediaContent.getCreatedCount());  
for (const item of [t11, t22, t33, t44, t55, ep11, ep22]) {
    console.log(item.getInfo());
}
t11.isAvailable = false;
console.log(t11.isAvailable);                     
pl1.items.push("мусор");
console.log(pl1.itemsCount);                     
pl1.addItem(t11);
pl1.addItem(t22);
pl1.addItem(ep11);
pl2.addItem(t33);
pl2.addItem(t44);
pl2.addItem(t55);
pl2.addItem(ep22);
console.log(pl1.itemsCount);                     
pl1.removeItem(2);
console.log(pl1.itemsCount);                    
player.volume = 80;
console.log(player.volume);        
try { 
    player.volume = 150; 
}
catch (e) { 
    console.log(e.message); 
}


// 10.1
const list = document.getElementById("catalog-list");
list.addEventListener('click', function(event) {
    const button = event.target.closest("button");
    if(!button) {
        return;
    }
    const action = button.dataset.action;
    const card = button.closest('.track-card');
    if (!card) {
        return;
    }
    const id = card.dataset.trackId;
    const track = tracks.find(item => item.id === Number(id));
    if(!track) {
        return;
    }
    if (action === "play") {
        if (!myPlaylist.hasItem(track.id)) {
            console.log("Сначала добавьте композицию в плейлист");
            return;
        }
        player.loadPlaylist(myPlaylist, track.id);
        player.play();
    }
    else if(action === "add") {
        if (myPlaylist.hasItem(track.id)) {
            playlistError.textContent = "Композиция уже добавлена в этот плейлист";
            return;
        }
        myPlaylist.addItem(track);
        renderActivePlaylist();
        saveState();
    }
    else if(action === "remove") {
        myPlaylist.removeItem(id);
        renderActivePlaylist();
        saveState();
    }
    else if(action === "favorite") {
        if (favoriteTrackIds.has(track.id)) {
            favoriteTrackIds.delete(track.id);
        } else {
            favoriteTrackIds.add(track.id);
        }
        sortOrgenre();
        saveState();
    }
    else {
        console.log("Неизвестное действие");
    }
});
// 10.2 - 10.3
const nextb = document.getElementById("btn-next");
nextb.addEventListener('click', function() {
    player.next();
});
const playb = document.getElementById("btn-play");
playb.addEventListener('click', function() {
    if (player.status === "play") {
        player.pause();
    }
    else {
        player.play();
    }
    playb.textContent = player.status === "play" ? "Пауза" : "Воспроизвести";
});
const prevb = document.getElementById("btn-prev");
prevb.addEventListener('click', function() {
    player.previous();
});
const count = document.getElementById("catalog-count");
const Plist = document.getElementById("playlist-list");
Plist.addEventListener('click', function(event) {
    const button = event.target.closest("button");
    if (!button) {
        return;
    }
    const action = button.dataset.action;
    if (action !== "remove") {
        return;
    }
    const id = Number(button.dataset.trackId);
    myPlaylist.removeItem(id);
    renderActivePlaylist();
    saveState();
});
const Pcount = document.getElementById("playlist-count");
const total = document.getElementById("playlist-total");
const tracks = [t11, t22, t33, t44, t55];
count.textContent = tracks.length;

function createTrackCard(track) {
    const card = document.createElement("div");
    card.className = "track-card";
    card.dataset.trackId = track.id;
    const cover = document.createElement("div");
    cover.className = "track-cover";
    cover.textContent = "Нет обложки";
    const music = document.createElement("h3");
    music.textContent = track.name;
    const artist = document.createElement("p");
    artist.textContent = track.artist;
    const album = document.createElement("p");
    if (track.album) {
        album.textContent = track.album;
    } else {
        album.textContent = "Альбом не указан";
    }
    const genre = document.createElement("p");
    genre.textContent = track.genre;
    const duration = document.createElement("p");
    duration.textContent = track.formattedDuration;
    const buttonPlay = document.createElement("button");
    buttonPlay.dataset.action = "play";
    buttonPlay.textContent = "Воспроизвести";
    const buttonAdd = document.createElement("button");
    buttonAdd.dataset.action = "add";
    buttonAdd.textContent = "Добавить в плейлист";
    // 11.3
    const buttonFavorite = document.createElement("button");
    buttonFavorite.dataset.action = "favorite";
    buttonFavorite.textContent = favoriteTrackIds.has(track.id)
        ? "Убрать из избранного" : "Добавить в избранное";
    card.append(cover, music, artist, album, genre, duration, buttonPlay, buttonAdd, buttonFavorite);
    return card;
}
function renderCatalog(tracks) {
    list.textContent = "";
    count.textContent = tracks.length;
    if(tracks.length === 0) {
        list.textContent = "Каталог пустой";
        return;
    }
    else {
        const fragment = document.createDocumentFragment();
        for(const track of tracks) {
            fragment.append(createTrackCard(track));
        }
        list.append(fragment);
    }
}
function renderPlaylist(playlist) {
    Plist.textContent = "";
    Pcount.textContent = playlist.itemsCount;
    if (playlist.itemsCount === 0) {
        Plist.textContent = "В плейлисте пока нету композиций";
        total.textContent = "0:00";
        return;
    }
    const totalSecond = playlist.getTotalDuration();
    const minutes = Math.floor(totalSecond / 60);
    const seconds = totalSecond % 60;
    if (seconds < 10) {
        total.textContent = `${minutes}:0${seconds}`;
    } else {
        total.textContent = `${minutes}:${seconds}`;
    }
    total.textContent = `${minutes}:${seconds}`;
    let number = 1;
    for (const track of playlist.items) {
        const li = document.createElement("li");
        const numberMusic = document.createElement("p");
        numberMusic.textContent = `${number}.`;
        const nameMusic = document.createElement("p");
        nameMusic.textContent = `Композиция: ${track.name}`;
        const authorMusic = document.createElement("p");
        authorMusic.textContent = `Исполнитель: ${track.artist}`;
        const durationMusic = document.createElement("p");
        durationMusic.textContent = `Продолжительность: ${track.formattedDuration}`;
        const buttonDelete = document.createElement("button");
        buttonDelete.textContent = "Удалить";
        buttonDelete.dataset.action = "remove";
        buttonDelete.dataset.trackId = track.id;
        li.append(numberMusic, nameMusic, authorMusic, durationMusic, buttonDelete);
        Plist.append(li);
        number++;
    }
}
// 10.4
const search = document.getElementById("search");
const genre = document.getElementById("genre-filter");
const sort = document.getElementById("sort-filter");

function sortOrgenre() {
    const stext = search.value;
    const sgenre = genre.value;
    const ssort = sort.value;
    let filterTracks = tracks.filter(track => {
        const mSearch = track.name.includes(stext) || track.artist.includes(stext);
        const mGenre = sgenre === "" || track.genre === sgenre;
        const mFavorite = !favoritesOnly.checked || favoriteTrackIds.has(track.id);
        return mSearch && mGenre && mFavorite;
    });
    if (ssort === "name") {
        filterTracks = [...filterTracks].sort((a, b) => {
            if (a.name < b.name) {
                return -1;
            }
            if (a.name > b.name) {
                return 1;
            }
            return 0;
        });
    }
    else if (ssort === "duration") {
        filterTracks = [...filterTracks].sort((a, b) => a.duration - b.duration);
    }
    renderCatalog(filterTracks);
}
// 10.5
function debounce(func, delay) {
    let timer;

    return function() {
        clearTimeout(timer);

        timer = setTimeout(function() {
            func();
        }, delay);
    };
}
const delayedSearch = debounce(sortOrgenre, 400);
search.addEventListener("input", delayedSearch);
genre.addEventListener("change", sortOrgenre);
sort.addEventListener("change", function() {
    sortOrgenre();
    saveState();
});

// 11.1
const playlistForm = document.getElementById("playlist-form");
const playlistError = document.getElementById("playlist-error");

playlistForm.addEventListener("submit", function(event) {
    event.preventDefault();
    const title = playlistForm.elements.title.value;
    if (!validTitle(title)) {
        return;
    }
    const description = playlistForm.elements.description.value;
    const access = playlistForm.elements.access.value;
    let id = 1;
    while (playlists.has(id)) {
        id++;
    }
    myPlaylist = new Playlist(id, title, description, access);
    playlists.set(id, myPlaylist);
    playlistForm.reset();
    renderPlaylists();
    saveState();
});

// 11.2
const playlists = new Map();
let myPlaylist = new Playlist(3, "Мой плейлист");
const playlistSelect = document.getElementById("playlist-select");
const playlistTitle = document.querySelector("#playlist h2");
const renameTitle = document.getElementById("rename-title");

function renderActivePlaylist() {
    playlistError.textContent = "";
    playlistTitle.textContent = myPlaylist.title;
    renderPlaylist(myPlaylist);
    player.loadPlaylist(myPlaylist);
    playb.textContent = player.status === "play" ? "Пауза" : "Воспроизвести";
}

function renderPlaylists() {
    playlistSelect.textContent = "";
    for (const playlist of playlists.values()) {
        const option = document.createElement("option");
        option.value = playlist.id;
        option.textContent = playlist.title;
        playlistSelect.append(option);
    }
    playlistSelect.value = myPlaylist.id;
    renderActivePlaylist();
}

playlistSelect.addEventListener("change", function() {
    myPlaylist = playlists.get(Number(playlistSelect.value));
    renderActivePlaylist();
    saveState();
});

document.getElementById("rename-playlist").addEventListener("click", function() {
    const title = renameTitle.value.trim();
    if (!validTitle(title, myPlaylist)) {
        return;
    }
    myPlaylist.title = title;
    renameTitle.value = "";
    renderPlaylists();
    saveState();
});

document.getElementById("delete-playlist").addEventListener("click", function() {
    playlists.delete(myPlaylist.id);
    if (playlists.size === 0) {
        const playlist = new Playlist(3, "Мой плейлист");
        playlists.set(playlist.id, playlist);
    }
    myPlaylist = playlists.values().next().value;
    renderPlaylists();
    saveState();
});

// 11.3
const favoriteTrackIds = new Set();
const favoritesOnly = document.getElementById("favorites-only");
favoritesOnly.addEventListener("change", sortOrgenre);

// 11.4
const storageKey = "soundNest";

function saveState() {
    const playlistData = [];
    for (const playlist of playlists.values()) {
        playlistData.push({
            id: playlist.id,
            title: playlist.title,
            description: playlist.description,
            access: playlist.access,
            trackIds: playlist.items.map(track => track.id)
        });
    }
    const state = {
        playlists: playlistData,
        favoriteTrackIds: [...favoriteTrackIds],
        activePlaylistId: myPlaylist.id,
        volume: player.volume,
        sort: sort.value
    };
    localStorage.setItem(storageKey, JSON.stringify(state));
}

// 11.5
function restorePlaylist(data, catalog) {
    const playlist = new Playlist(data.id, data.title, data.description, data.access);
    for (const id of data.trackIds) {
        const track = catalog.find(item => item.id === id);
        if (track && !playlist.hasItem(id)) {
            playlist.addItem(track);
        }
    }
    return playlist;
}

function restoreState() {
    const saved = localStorage.getItem(storageKey);
    if (saved === null) {
        return;
    }
    let state;
    try {
        state = JSON.parse(saved);
    } catch (error) {
        return;
    }
    if (!state || !state.playlists.length) {
        return;
    }
    playlists.clear();
    for (const data of state.playlists) {
        const playlist = restorePlaylist(data, tracks);
        playlists.set(playlist.id, playlist);
    }
    myPlaylist = playlists.get(state.activePlaylistId) || playlists.values().next().value;
    for (const id of state.favoriteTrackIds) {
        if (tracks.some(track => track.id === id)) {
            favoriteTrackIds.add(id);
        }
    }
    volumeInput.value = state.volume;
    sort.value = state.sort;
}

// 11.6
function validTitle(title, renamedPlaylist) {
    if (title.length < 2 || title.length > 40) {
        playlistError.textContent = "Название должно содержать от 2 до 40 символов";
        return false;
    }
    for (const playlist of playlists.values()) {
        if (playlist !== renamedPlaylist && playlist.title.toLowerCase() === title.toLowerCase()) {
            playlistError.textContent = "Плейлист с таким названием уже существует";
            return false;
        }
    }
    return true;
}

playlists.set(myPlaylist.id, myPlaylist);
restoreState();
player.volume = Number(volumeInput.value);
volumeValue.textContent = player.volume;
renderPlaylists();
sortOrgenre();
