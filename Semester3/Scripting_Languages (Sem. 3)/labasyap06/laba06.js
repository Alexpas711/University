/* 1 */
const coordinates = [53.902284, 27.561831, 215];
const [latitude, longitude, altitude = 0] = coordinates;
console.log(latitude);
console.log(longitude);
console.log(altitude);
function showLocation(latitude, longitude, altitude = 0) {
  console.log(`Координаты: ${latitude}, ${longitude}. Высота: ${altitude} м.`);
}
showLocation(...coordinates);
/* 2 */
const user = {
  id: 17,
  firstName: 'Анна',
  lastName: 'Ковалева',
  email: 'anna@example.com',
  role: 'student',
  isActive: true,
};
let {id: userId, firstName: name, lastName: surname, avatar = 'default-avatar.png', ...userDetails} = user;
let admin = {...user, role: 'admin', permissions: ['read', 'create', 'edit'],};
console.log(userId, name, surname, avatar);
console.log(userDetails);
console.log(admin);
console.log(user); 
/*  */
const eventdop = {
  id: 101,
  title: 'Frontend Meetup',
  category: 'education',
  location: {
    building: {
      name: 'Главный корпус',
      address: {
        city: 'Минск',
        street: 'ул. Свердлова',
        buildingNumber: '13а',
      },
    },
    room: {
      number: '305',
      floor: 3,
    },
  },
  schedule: {
    date: '2026-10-15',
    time: {
      start: '18:00',
      end: '20:30',
    },
  },
}
let {id: id2, title: title2, category: category2, location: {building:{name: name2, address: {city: city2, street: street2, buildingNumber: buildingNumber2}}}} = eventdop
/* 3 */
const event = {
  id: 101,
  title: 'Frontend Meetup',
  category: 'education',
  location: {
    building: {
      name: 'Главный корпус',
      address: {
        city: 'Минск',
        street: 'ул. Свердлова',
        buildingNumber: '13а',
      },
    },
    room: {
      number: '305',
      floor: 3,
    },
  },
  schedule: {
    date: '2026-10-15',
    time: {
      start: '18:00',
      end: '20:30',
    },
  },
  organizer: {
    profile: {
      firstName: 'Мария',
      lastName: 'Соколова',
      contacts: {
        email: 'maria@example.com',
        phone: '+375291234567',
      },
    },
  },
  participants: [
    {
      id: 1,
      name: 'Анна',
      status: 'confirmed',
    },
    {
      id: 2,
      name: 'Иван',
      status: 'waiting',
    },
    {
      id: 3,
      name: 'Ольга',
      status: 'confirmed',
    },
  ],
};
let {id, title} = event;
let {location: {building: {name : buildingname}}} = event;
let {location: {building: {address: {city, street, buildingNumber}}}} = event;
let {location: {room: {number, floor}}} = event;
let {schedule: {date}} = event;
let {schedule: { time: {start, end}}} = event;
let {organizer: {profile: {firstName, lastName, contacts: {email}}}} = event;
let {participants} = event;
console.log(`${title} пройдет ${date} с ${start} до ${end} по адрнсу: ${city}, ${street}, ${buildingNumber}, ${buildingname}, аудитория ${number}. Организатор: ${lastName} ${firstName}`);
let participantsFl = participants.filter(({status}) => status === 'confirmed').map(({name}) => name);
console.log(participantsFl);
/* 4 */
const profile = {
  id: 7,
  name: 'Ирина',
  settings: {
    theme: 'light',
    language: 'ru',
    notifications: {
      email: true,
      push: true,
      sms: false,
    },
  },
};

let updatedProfile = {...profile, name: 'Ирина Петрова', settings: {...profile.settings, theme: 'dark', notifications: {...profile.settings.notifications, push: false}}};
console.log(updatedProfile);
/* 5 */
const events = [
  {
    id: 1,
    title: 'JavaScript Meetup',
    category: 'education',
    participants: 35,
  },
  {
    id: 2,
    title: 'University Run',
    category: 'sport',
    participants: 48,
  },
];

const newEvent = {
  id: 3,
  title: 'Design Workshop',
  category: 'education',
  participants: 20,
};
let eventsWithNewEvent = [...events, newEvent];             
function updateEvent(events, eventId, changes) {
   return events.map(event => {
    if(event.id === eventId) {
        return {...event, ...changes};
    }
    return event;
   });
}
const updatedEvents = updateEvent(
  eventsWithNewEvent,
  2,
  {
    title: 'Autumn University Run',
    participants: 55,
  }
);
console.log(updatedEvents);        
console.log(eventsWithNewEvent);   
console.log(events); 
/* 6 */
function calculateAverage(...values) {
    if(values.length === 0 || !values.every(Number.isFinite)) {
        return 'некорректные данные';
    }
    const result = values.reduce((sum, current) => sum + current, 0);
    return result/values.length;
}
console.log(calculateAverage(8, 9, 10));
// 9

console.log(calculateAverage(5, 7, 8, 10));
// 7.5
const marks = [6, 8, 10];
console.log(calculateAverage(...marks));
/* 7 */
const data = {
  project: {
    info: {
      name: 'Digital Space',
      version: '2.4.0',
      authors: [
        {
          id: 1,
          profile: {
            name: 'Анна',
            contacts: {
              email: 'anna@example.com',
              social: {
                telegram: '@anna_dev',
              },
            },
          },
        },
        {
          id: 2,
          profile: {
            name: 'Иван',
            contacts: {
              email: 'ivan@example.com',
              social: {
                telegram: '@ivan_dev',
              },
            },
          },
        },
      ],
    },
    settings: {
      interface: {
        language: 'ru',
        theme: {
          name: 'dark',
          colors: {
            primary: '#6c5ce7',
          },
        },
      },
      features: {
        registration: true,
        notifications: true,
        analytics: false,
      },
    },
    statistics: {
      users: {
        total: 1250,
        activity: {
          today: 145,
          week: 684,
          month: 1027,
        },
      },
    },
  },
};
let {
    project: {
        info: {
            name: projectName,
            version, 
            authors: [firstAuthor, ...otherAuthors],
            authors: [{
                profile: {
                    name: firstAuthorName,
                    contacts: {
                        email: firstemail,
                        social: {telegram},
                    },
                },
            }],
        },
        settings: {
            interface: {
                language,
                theme: {
                    name: themename,
                    colors: {
                        primary: primaryColor,
                        secondaryColor = '#ffffff'
                    },
                },
            },
            features: {
                registration,
                notifications
            },
        },
        statistics: {
            users : {
                total: totalUsers,
                activity: {
                    today,
                    week,
                    month
                }
            }
        }
    },
    
} = data;