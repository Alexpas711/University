/* 1 */
const firstSchedule = [[101, 102],[103],[104, 105],];
const secondSchedule = [[201],[202, 203],];
function mergeEventIds(firstSchedule, secondSchedule) {
  const merged = firstSchedule.concat(secondSchedule);
  return merged.reduce((acc, subArray) => {
    return acc.concat(subArray);
  }, []);
}
const arr1 = mergeEventIds(firstSchedule, secondSchedule);
function Sum(arrsum) {
  return arrsum.reduce((sum, current) =>sum + current, 0);
}
console.log(Sum(arr1));
console.log(mergeEventIds(firstSchedule, secondSchedule));
/* 2 */
const participants = [12,[5, 8],[3, [7, 10]],[],];
function sumParticipants(data) {
return data.reduce((sum, current) => {
    if(Array.isArray(current)) {
        return sum + sumParticipants(current);
    }
    return sum + current;
},0)
}
console.log(sumParticipants(participants));
/* 3 */
function groupAvailableEvents(events) {
  return events
    .filter((event) => event.participants < event.capacity) 
    .reduce((acc, event) => {
      const category = event.category;

      if (!acc[category]) {
        acc[category] = [];
      }

      acc[category].push(event);
      return acc;
    }, {});
}

const events = [
  {
    title: 'Frontend Meetup',
    category: 'education',
    participants: 45,
    capacity: 60,
  },
  {
    title: 'Campus Run',
    category: 'sport',
    participants: 30,
    capacity: 30,
  },
  {
    title: 'JavaScript Workshop',
    category: 'education',
    participants: 18,
    capacity: 25,
  },
  {
    title: 'Music Evening',
    category: 'culture',
    participants: 70,
    capacity: 100,
  },
];
console.log(events[1].category);
console.log(groupAvailableEvents(events));
/* 4 */
function analyzeEventTitle(title) {
  const words = title.split(' ').filter((word) => word.length > 0);
  const wordCount = words.length;
  const longestWord = words.reduce((acc, word) => (word.length > acc.length ? word : acc),'');
  const totalLength = words.reduce((acc, word) => acc + word.length, 0);
  const averageLength = wordCount > 0 ? totalLength / wordCount : 0;
  return { wordCount, longestWord, averageLength };
}
console.log(analyzeEventTitle('  JavaScript   for modern interfaces  '));
/* 5 */
function mergeSettings(...settings) {
  return Object.assign({}, ...settings);
}
const defaultSettings = {
  theme: 'light',
  language: 'ru',
  pageSize: 10,
};
const userSettings = {
  theme: 'dark',
  pageSize: 20,
};
const sessionSettings = {
  language: 'en',
};
const result = mergeSettings(
  defaultSettings,
  userSettings,
  sessionSettings
);
console.log(result);
/* 6 */
function createStorageBar(used, limit, length) {
  if ( typeof used !== 'number' || typeof limit !== 'number' || typeof length !== 'number' ||
    isNaN(used) ||isNaN(limit) ||isNaN(length) ||
    used < 0 ||limit <= 0 ||used > limit ||length <= 0 || 
    !Number.isInteger(length)) {
    return 'Некорректные данные';
  }
  const filled = Math.round((used / limit) * length);
  const empty = length - filled;
  return '#'.repeat(filled) + '-'.repeat(empty);
}
function createStorageReport(storages, length) {
  return storages.map((item) => {
    const user = item.user;
    const used = item.used;
    const limit = item.limit;
    const bar = createStorageBar(used, limit, length);

    if (bar === 'Некорректные данные') {
      return `${user}: Некорректные данные`;
    }

    const percent = Math.round((used / limit) * 100);

    return `${user}: ${bar} ${percent}%`;
  });
}
const storages = [
  { user: 'Анна', used: 45, limit: 60 },
  { user: 'Максим', used: 100, limit: 100 },
];
console.log(createStorageReport(storages, 10));

