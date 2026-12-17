/* 1 */
function debounce(callback, delay) {
    let timerId;                        
    return function (...args) {         
        clearTimeout(timerId);
        timerId = setTimeout(() => {
            callback(...args);
        }, delay);
    };
}
function searchEvents(query) {
    console.log(`Выполняется поиск: ${query}`);
}
const searchInput = document.querySelector('#search');

const handleSearch = debounce(searchEvents, 500);

searchInput.addEventListener('input', (event) => {
  handleSearch(event.target.value);
});
/* 2 */
function once(callback) {
    let called = false;
    let result;
        return function(...args) {
            if(!called) {
                called = true;
                result = callback(...args);
            }
            return result;  
        }
}
function submitForm() {
  console.log('Форма отправлена');
}

const submitOnce = once(submitForm);

submitOnce();
submitOnce();
submitOnce();
const initialize = once(() => {
  return 'Приложение инициализировано';
});
console.log(initialize());
// 'Приложение инициализировано'
console.log(initialize());
// 'Приложение инициализировано'
/* 3 */
const events = [
  {
    id: 1,
    title: 'JavaScript Meetup',
    category: 'education',
    isActive: true,
  },
  {
    id: 2,
    title: 'University Run',
    category: 'sport',
    isActive: false,
  },
  {
    id: 3,
    title: 'React Workshop',
    category: 'education',
    isActive: true,
  },
];
function filterBy(property) {
    return function(value) {
        return function(items) {
            return items.filter(item => item[property] === value);
        }
    }
}
const filterByCategory = filterBy('category');
const filterEducationEvents = filterByCategory('education');

console.log(filterEducationEvents(events));
/* 4 */
const users = [
  'Анна',
  'Иван',
  'Мария',
  'Алексей',
  'Ольга',
  'Максим',
  'Елена',
];
function* createBatches(items, batchSize) {
    if(!Number.isInteger(batchSize) || batchSize <= 0) {
        throw new Error('BatchSize должен быть больше 0 и целым числом');
    }
    for(let i = 0; i < items.length; i += batchSize) {
        yield items.slice(i, i + batchSize);
    }
}
const batches = createBatches(users, 3);
console.log(batches.next());
console.log(batches.next());
console.log(batches.next());
console.log(batches.next());
/* 5 */
function createRegistrationHandler(eventId, callback) {
    return function (event) {
        callback(eventId, event);
    };
}
function registerForEvent(eventId) {
  console.log(`Регистрация на мероприятие ${eventId}`);
}

const handleFirstEvent = createRegistrationHandler(
  101,
  registerForEvent
);

const handleSecondEvent = createRegistrationHandler(
  205,
  registerForEvent
);

handleFirstEvent();
// 'Регистрация на мероприятие 101'

handleSecondEvent();
// 'Регистрация на мероприятие 205'
const button = document.querySelector('#register-button');

button.addEventListener(
  'click',
  createRegistrationHandler(101, registerForEvent)
);
