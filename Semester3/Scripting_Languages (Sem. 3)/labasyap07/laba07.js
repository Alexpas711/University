/* 1 */
function Product(id, title, price, category) {
    if (!Number.isFinite(price) || price <= 0) {
        throw new Error("Цена должна быть положительным числом");
    };
    this.id = id;
    this.title = title;
    this.price = price;
    this.category = category;
    this.isAvailable = true;

    this.getInfo = function() {
       return "Номер: " + this.id + ", Имя: " + this.title + ", Цена: " + this.price + ", Категория: " + this.category + ", Доступен: " + this.isAvailable;
    };

    this.changePrice = function(newPrice) {
       if (!Number.isFinite(newPrice) || newPrice <= 0) {
            console.log("Ошибка ввода");
            return;
        }
        this.price = newPrice;
    };

    this.applyDiscount = function(percent) {
        if (!Number.isFinite(percent) || percent < 0 || percent > 100) {
            console.log("Ошибка ввода");
            return;
        }
        this.price = this.price * (1 - percent / 100);
    };

    this.disable = function() {
        this.isAvailable = false;
    };

    this.enable = function() {
        this.isAvailable = true;
    };
}
const product1 = new Product(1, "Яблоко", 2, "Фрукты");
const product2 = new Product(2, "Бананы", 4, "Фрукты");
console.log(product1.getInfo());
product1.changePrice(4);
product1.applyDiscount(50);
product1.disable();
console.log(product1.getInfo());
/* 2 */
function ShoppingCart(customerName) {
    this.customerName = customerName;
    this.currency = "BYN";
    this.items =[]; //id title price quantity
    this.discount = 0;

    this.addItem = function(product, quantity) {
        if (!product.isAvailable) {
            console.log("Ошибка ввода");
            return;
        }
        if(!Number.isInteger(quantity) || quantity <= 0) {
            console.log("Ошибка ввода");
            return;
        }
        const productf = this.items.find(item => item.id === product.id);
        if(productf) {
            productf.quantity += quantity;
        }
        else {
            this.items.push({id: product.id, title: product.title, price: product.price, quantity});
        }
    };

    this.removeItem = function(productId) {
        this.items = this.items.filter(item => item.id !== productId);
    };

    this.changeQuantity = function(productId, quantity) {
        if(!Number.isInteger(quantity) || quantity <= 0) {
            console.log("Ошибка ввода");
            return;
        }
        const productChange = this.items.find(item => item.id === productId);
        if (!productChange) {
            console.log("Товар не найден");
            return;
        }
        else {
            productChange.quantity = quantity;
        }
    };

    this.setDiscount = function(percent) {
        if (!Number.isFinite(percent) || percent < 0 || percent > 100) {
            console.log("Ошибка ввода");
            return;
        }
        this.discount = percent;
    };

    this.getTotalBeforeDiscount = function() {
        return this.items.reduce((sum, item) => sum + (item.price * item.quantity), 0);
    };

    this.getTotal = function() {
        return this.items.reduce((sum, item) => sum + (item.price * (1 - this.discount / 100) * item.quantity), 0);
    };

    this.getSummary = function() {
        return this.items.map(item => item.title + ": " + item.quantity + " шт. по " + item.price + " " + this.currency)
    };
} 
const cart1 = new ShoppingCart("Корзина1");
const product22 = new Product(1, "Яблоко", 2, "Фрукты");
cart1.addItem(product22, 2);
cart1.addItem(product22, 3);
console.log(cart1.items);  
console.log(product22);    
cart1.addItem(product22, 2);
cart1.removeItem(2);
console.log(cart1.items);   
cart1.addItem(product2, 5);
cart1.changeQuantity(2, 2);
console.log(cart1.items);       
cart1.changeQuantity(2, 0);      
cart1.changeQuantity(99, 3); 
console.log(cart1.getTotalBeforeDiscount()); 
console.log(cart1.getSummary());
/* 3 */
function DeliveryTariff(title, basePrice, pricePerKilogram, maxWeight) {
    if(!Number.isFinite(basePrice) || basePrice < 0) {
        console.log("Ошибка ввода 3");
    }
    if(!Number.isFinite(pricePerKilogram) || pricePerKilogram < 0) {
        console.log("Ошибка ввода 3");
    }
    if(!Number.isFinite(maxWeight) || maxWeight < 0) {
        console.log("Ошибка ввода 3");
    }

    this.title = title;
    this.basePrice = basePrice;
    this.pricePerKilogram = pricePerKilogram;
    this.maxWeight = maxWeight;

    this.canDeliver = function(weight) {
        return weight <= this.maxWeight;
    };

    this.calculate = function(weight) {
        if(!this.canDeliver(weight)) {
            return null;
        }
        else {
            return this.basePrice + weight * this.pricePerKilogram;
        }
    };

    this.getInfo = function(weight) {
        const sum3 = this.calculate(weight);
        return this.title + ": вес" + weight + "кг, цена:" + sum3;
    }

    const shop = new DeliveryTariff("магазин1", 10, 3, 20);
    console.log(shop.getInfo(10));
}
/* 4 */
const interfaceSettings = {
  _theme: 'light',
  _fontSize: 16,
  _language: 'ru',
    get theme() {
        return this._theme;
    },
    set theme(value) {
        if(value !== "light" && value !== "dark") {
            console.log("Ошибка 4");
            return;
        }
        this._theme = value;
    },
    get fontSize() {
        return this._fontSize;
    },
    set fontSize(value) {
        if(!Number.isFinite(value) || value < 0) {
            console.log("Ошибка 4");
            return;
        }
        this._fontSize = value;
    },
    get language() {
        return this._language;
    }, 
    set language(value) {
        if(value !== "en" && value !== "ru") {
            console.log("Ошибка 4");
            return;
        } 
        this._language = value;
    },
    get cssClasses() {
        return "theme: " + this.theme + " fontSize: " + this.fontSize + " language: " + this.language;
    },
    get summary() {
        return "тема: " + this.theme + ",  размер: " + this.fontSize + ", язык: " + this.language;
    },
    reset() {
        this.theme = "light";
        this.fontSize = 16;
        this.language = "ru";
    }
};
interfaceSettings.theme = "dark";
console.log(interfaceSettings.theme);  
interfaceSettings.fontSize = 20;
console.log(interfaceSettings.fontSize);  
interfaceSettings.language = "en";
console.log(interfaceSettings.language);  
interfaceSettings.reset();
console.log(interfaceSettings.summary);
/* 5 */
const player = {
    tracks: [
        {
        id: 1,
        title: 'Midnight City',
        artist: 'M83',
        },
        {
        id: 2,
        title: 'Instant Crush',
        artist: 'Daft Punk',
        },
        {
        id: 3,
        title: 'Intro',
        artist: 'The xx',
        },
    ],
    _currentTrackIndex: 0,
    _volume: 50,
    isPlaying: false,
    get currentTrack() {
        return this.tracks[this._currentTrackIndex];
    },
    get volume() {
        return this._volume;
    },
    set volume(value) {
        if(!Number.isInteger(value) || value < 0 || value > 100) {
            console.log("Ошибка 5");
            return;
        }
        this._volume = value;
    },
    get status() {
        return "title: " + this.currentTrack.title + " artist: " + this.currentTrack.artist + " volume: " + this.volume + " play/pause: " + this.isPlaying ? "play" : "pause";
    },
    play() {
        this.isPlaying = true;
    },
    pause() {
        this.isPlaying = false;
    },
    next() {
        if(this._currentTrackIndex === this.tracks.length - 1) {
            this._currentTrackIndex = 0;
        }
        else {
            this._currentTrackIndex++;
        }
    },
    previous() {
        if(this._currentTrackIndex === 0) {
            this._currentTrackIndex = this.tracks.length - 1;
        }
        else {
            this._currentTrackIndex--;
        }
    }
};
console.log(player.status);                 
player.play();
console.log(player.status);                  
console.log(player.isPlaying); 
console.log(player.currentTrack.title);      
player.next();
console.log(player.currentTrack.title);      
player.next();
console.log(player.currentTrack.title);      
player.next();
console.log(player.currentTrack.title);   
player.previous();
console.log(player.currentTrack.title);     
player.previous();
console.log(player.currentTrack.title);
player.volume = 80;
console.log(player.volume)
player.volume = 0;
console.log(player.volume); ;                  
console.log(player.tracks.length); 
console.log(player.status); 