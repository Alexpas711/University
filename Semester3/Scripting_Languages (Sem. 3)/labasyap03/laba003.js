/* 1 */
const firstSchedule = [
  [101, 102],
  [103],
  [104, 105],
];

const secondSchedule = [
  [201],
  [202, 203],
];

function mergeEventIds(firstSchedule, secondSchedule) {
    const result = firstSchedule.concat(secondSchedule);
    return result.reduce((count, current) => {return(count.concat(current))}, []);
}
/* 2 */
const participants = [
  12,
  [5, 8],
  [3, [7, 10]],
  [],
];
function sumParticipants(participants) {
    return participants.reduce((sum, current) => { 
    if(Array.isArray(current)) {
        return sum + sumParticipants(current);       
    }
    return sum + current}, 0);
}
/* 3 */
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

function groupAvailableEvents(events) {
    
}
