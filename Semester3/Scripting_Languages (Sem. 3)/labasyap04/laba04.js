/* 1 */
let Categories = new Set();
function addCategory(Category) {
    Categories.add(Category);
}
function removeCategory(Category) {
    Categories.delete(Category);
}
function hasCategory(Category) {
    return Categories.has(Category);
}
function getCategoriesCount() {
    return Categories.size;
}
function getCategories() {
    return [...Categories].sort();
}
addCategory('Спорт');
addCategory('Образование');
addCategory('Развлечения');
addCategory('Спорт');                 
console.log(getCategoriesCount());    
console.log(hasCategory('Спорт'));    
console.log(getCategories());         
removeCategory('Спорт');
console.log(hasCategory('Спорт'));    
console.log(getCategoriesCount()); 
/* 2 */
const events = [
  {
    id: 1,
    title: 'Вечер настольных игр',
    category: 'Развлечения',
    participants: 24,
    isActive: true,
  },
  {
    id: 2,
    title: 'Frontend Meetup',
    category: 'Образование',
    participants: 40,
    isActive: true,
  },
  {
    id: 3,
    title: 'Осенний забег',
    category: 'Спорт',
    participants: 18,
    isActive: false,
  },
];
const map1 = new Map();
for (const event of events) {
    map1.set(event.id, event);
}
console.log(map1);
function getEventId(id) {
    return events.find(item => item.id === id);
}
function getEventsActive() {
    return events.filter(item => item.isActive == true)
}
function getEventsCategory(category) {
    return events.filter(item => item.category === category);
}
function getEventsParticipants() {
    return events.filter(item => item.participants === 0).length > 0;
}
function sortEvents() {
    return [...events].sort(function(a, b) {return a.participants - b.participants; });
}
function getEventsTitles() {
    return [...events].map(item => item.title);
}
function getEventsNumber() {
    return [...events].reduce((sum, count) => sum + count.participants, 0);
}
console.log(getEventId(2));
console.log(getEventsActive());
console.log(getEventsCategory('Спорт'));
console.log(getEventsParticipants()); 
console.log(sortEvents());
console.log(getEventsTitles());
console.log(getEventsNumber());
/* 3 */
const registrations = new Map();

registrations.set(1, {
  title: 'Вечер настольных игр',
  participants: 2,
  price: 10,
});
function addRegistration(id, title, participants, price) {
    if (registrations.has(id)) {
        let lastRegistration = registrations.get(id);

        registrations.set(id, {
            title: title,
            participants: lastRegistration.participants + participants,
            price: price
        });
    } else {
        registrations.set(id, { title, participants, price });
    }
}
function hasRegistration(id) {
    return registrations.has(id);
}
function removeRegistration(id) {
    registrations.delete(id);
}
function addParticipants(id, count) {
    if(registrations.has(id)) {
        let registration = registrations.get(id);
        registration.participants = count;
        registrations.set(id, registration);
    }
}
function addPrice(id, newPrice) {
    if(registrations.has(id)) {
        let registration = registrations.get(id);
        registration.price = newPrice;
        registrations.set(id, registration);
    }
}
function sizeRegistration() {
    return registrations.size;
}
function TotalTicket() {
    let all = 0;
    for (let item of registrations.values()) {
        all += item.participants;
    }
    return all;
}
function AllPrice() {
    let allprice = 0;
    for (let item of registrations.values()) {
        allprice += item.participants * item.price;
    }
    return allprice;
}
addRegistration(1, 'Вечер настольных игр', 3, 10);  
addRegistration(2, 'Frontend Meetup', 4, 20);       
console.log(hasRegistration(2));   
console.log(sizeRegistration());   
console.log(TotalTicket());        
console.log(AllPrice());           
addParticipants(2, 6);             
addPrice(2, 25);                   
console.log(TotalTicket());        
console.log(AllPrice());          
removeRegistration(1);
console.log(sizeRegistration());   
console.log(hasRegistration(1));  
/*  */
const dopmap1 = new Map();
dopmap1.set(1, {number1: 100});
dopmap1.set(2, {number1: 200});
let sum = 0;
for (let number of dopmap1.values()) {
    sum += number.number1;
}
console.log(sum);
/* 4 */
const statistics = {
  education: 12,
  sport: 8,
  entertainment: 15,
};
const categories = Object.keys(statistics);
console.log(categories);
const number = Object.values(statistics);
console.log(number);

for (let [key, value] of Object.entries(statistics)) {
    console.log(`${key}: ${value}`);
}

let totalEvents = 0;
for (const count of Object.values(statistics)) {
    totalEvents += count;
}
console.log(totalEvents); 
function newObject() {
    const arr = Object.entries(statistics);
    const filterlast = arr.filter(item => item[1] > 10);
    const statistics10 = Object.fromEntries(filterlast);
    return statistics10;
}
/* 5 */
const cache = new WeakMap();

function getEventStatistics(event) {
    if (cache.has(event)) {
        console.log('Результат получен из кеша');
        return cache.get(event);
    }

    console.log('Выполняется расчёт');
    
    const result = {
        availablePlaces: 16,
        occupancyPercent: 60,
    };

    cache.set(event, result);
    return result;
}
const event1 = { id: 1, title: 'Настолки' };
getEventStatistics(event1);        
getEventStatistics(event1);
getEventStatistics({ ...event1 });
