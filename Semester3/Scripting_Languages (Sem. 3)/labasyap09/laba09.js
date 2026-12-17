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
    constructor(id, title) {
        this.id = id;
        this.title = title;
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
        for(let i = 0; i < this.#items.length; i++){
            if(this.#items[i].id === id) {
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
/* 4 */
class Player {
    #queue = [];
    #runningIndex = -1;
    #volume = 0;
    #status = "play";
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
    loadPlaylist(playlist) {
        this.#queue = playlist.items;
        this.#runningIndex = 0;
        console.log(`Плейлист - ${playlist.title}`);
    }
    play() {
        this.#status = "play";
        console.log(this.currentItem.getInfo());
    }
    pause() {
        this.#status = "pause";
        console.log(this.currentItem.name);
    }
    next() {
        if(this.#runningIndex < this.#queue.length - 1) {
            this.#runningIndex++;
        }
        console.log(this.currentItem.name);
    }
    previous() {
        if (this.#runningIndex > 0) {
            this.#runningIndex--;
        }
        console.log(this.currentItem.name);
    }
}
/* 5 */
const t11 = new Track(1, "Music1", 205, "music/1.mp3", "Artist1", "Album1", "Pop");
const t22 = new Track(2, "Music2", 242, "music/2.mp3", "Artist2", "Album2", "Rock");
const t33 = new Track(3, "Music3", 183, "music/3.mp3", "Artist3", "Album3", "Jazz");
const t44 = new Track(4, "Music4", 204, "music/4.mp3", "Artist4", "Album4", "Pop");
const t55 = new Track(5, "Music5", 225, "music/5.mp3", "Artist5", "Album5", "Rock");
const ep11 = new PodcastEpisode(6, "Как работает браузер", 1800, "audio/12.mp3", "Author1", "Web Inside", 12);
const ep22 = new PodcastEpisode(7, "Что такое DOM", 1500, "audio/13.mp3", "Author1", "Web Inside", 13);
const pl1 = new Playlist(1, "Playlist1");
const pl2 = new Playlist(2, "Playlist2");
const player = new Player();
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
player.loadPlaylist(pl1);
player.play();
player.next();
player.pause();
player.previous();
player.volume = 80;
console.log(player.volume);        
try { 
    player.volume = 150; 
}
catch (e) { 
    console.log(e.message); 
}

const list = document.getElementById("catalog-list");
const count = document.getElementById("catalog-count");
const Plist = document.getElementById("playlist-list");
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
    buttonPlay.textContent = "Воспроизвести";
    const buttonAdd = document.createElement("button");
    buttonAdd.textContent = "Добавить в плейлист";
    card.append(cover, music, artist, album, genre, duration, buttonPlay, buttonAdd);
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
        li.append(numberMusic, nameMusic, authorMusic, durationMusic, buttonDelete);
        Plist.append(li);
        number++;
    }
}
const myPlaylist = new Playlist(3, "Мой плейлист");

myPlaylist.addItem(t11);
myPlaylist.addItem(t22);

renderCatalog(tracks);
renderPlaylist(myPlaylist);