/* 1 TASK */
let a = 5;
let name = "Name";
let i = 0;
let double = 0.23;
let result = 1/0;
let answer = true;
let no = null;
console.log(typeof a);
console.log(typeof name);
console.log(typeof i);
console.log(typeof double);
console.log(typeof result);
console.log(typeof answer);
console.log(typeof no);
/* 2 TASK */
let b = 5;
let a1 = 45;
let a2 = 21;
let N1 = Math.floor(a1/b); 
let N2 = Math.floor(a2/b); 
console.log(`Количество квадратов: ${N1*N2}`);
/* 3 TASK */
let i3 = 2;
let a3 = ++i3;
let b3 = i3--;
if (a3 < b3) {
    console.log('Первое значение меньше второго');
}
else if (a3 > b3) {
    console.log('Первое значение больше второго');
}
else {
    console.log('Оба значения равны');
}
/* 4 TASK */
let result1 = "Котик" === "котик" ? "Равны" : "Не равны";
let result2 = "Котик" === "китик" ? "Равны" : "Не равны";
let result3 = "Кот" === "Котик" ? "Равны" : "Не равны";
let result4 = "Привет" === "Пока" ? "Равны" : "Не равны";
let result5 = 73 === "53" ? "Равны" : "Не равны";
let result6 = false === 0 ? "Равны" : "Не равны"; 
let result7 = 54 === true ? "Равны" : "Не равны";
let result8 = 123 === false ? "Равны" : "Не равны";
let result9 = true === "3" ? "Равны" : "Не равны";
let result10 = 3 === "5мм" ? "Равны" : "Не равны";
let result11 = 8 === "-2" ? "Равны" : "Не равны";
let result12 = 34 === "34" ? "Равны" : "Не равны"; 
let result13 = null === undefined ? "Равны" : "Не равны"; 

console.log(`"Котик" и "котик": ${result1}`);
console.log(`"Котик" и "китик": ${result2}`);
console.log(`"Кот" и "Котик": ${result3}`);
console.log(`"Привет" и "Пока": ${result4}`);
console.log(`73 и "53": ${result5}`);
console.log(`false и 0: ${result6}`);
console.log(`54 и true: ${result7}`);
console.log(`123 и false: ${result8}`);
console.log(`true и "3": ${result9}`);
console.log(`3 и "5мм": ${result10}`);
console.log(`8 и "-2": ${result11}`);
console.log(`34 и "34": ${result12}`);
console.log(`null и undefined: ${result13}`);
/* 5 TASK */
let name5 = prompt("Введите ваше имя: ");
let nameteacher = "Кудлацкая Марина Федоровна";
if (nameteacher.includes(name5)) {
    console.log("Введенные данные верны");
}
else {
    console.log("Введенные данные не верны");
}
/* 6 TASK */
let exam_russain = true;
let exam_math = true;
let exam_english = true;
if(exam_russain && exam_math && exam_english) {
    console.log("переведут на следующий курс");
}
else if(!exam_english && !exam_math && !exam_russain) {
    console.log("отчислят");
}
else {
    console.log("пересдача");
}
/* 7 TASK */
console.log(true + true);
console.log(0 + "5");
console.log(5 + "мм");
console.log(8/Infinity);
console.log(9 * "\n9");
console.log(null - 1); 
console.log("5" - 2);
console.log("5px" - 3);  
console.log(true - 3);
console.log(0 && 7);
console.log(7 && 0);
console.log(7 && 6);
console.log(0 || 7);
console.log(7 || 0);
console.log(7 || 6);
console.log(6 || 7 || 5);
/* 8 TASK */
for (let X = 1; X <= 10; X++) {
    if (X % 2 == 0) {
        console.log(X + 2);
    }
    else {
        console.log(X+"mm");
    }
}
/* 9 TASK */
const week1 = {
    1: 'Понедельник',
    2: 'Вторник',
    3: 'Среда',
    4: 'Четверг',
    5: 'Пятница',
    6: 'Суббота',
    7: 'Воскресенье'
}
let daynumber1 = parseInt(prompt("Введите номер дня недели (1-7):"));
if (daynumber1 <= 7 && daynumber1 >= 1) {
    console.log(week1[daynumber1]);
} else {
    console.log("Ошибка ввода");
}

const week2 = ['Понедельник','Вторник','Среда','Четверг','Пятница','Суббота','Воскресенье'];
let daynumber2 = parseInt(prompt("Введите номер дня недели (1-7):"));
if (daynumber2 <= 7 && daynumber2 >= 1) {
    console.log(week2[daynumber2-1]);
} else {
    console.log("Ошибка ввода");
}
/* 10 TASK */
function strfull(str1 = 10, str2, str3){
console.log("Параметр 1: " + str1 + "Параметр 2: " + str2 + "Параметр 3: " + str3);
}
let str1, str2;
let str3 = prompt("Введите строку: ");
strfull(str1, str2,str3);
/* 11 TASK */
let a11 = Number(prompt("Введите a: "));
let b11 = Number(prompt("Введите b: "));

function params1(a11, b11) {
    if(a11 == b11) {
        return a11 * 4;
    }  
    else { 
        return a11 * b11;
    }
}
console.log(params1(a11, b11));

let params2 = function(a11, b11){
    if(a11 == b11) {
        return a11 * 4;
    }  
    else { 
        return a11 * b11;
    }
}
console.log(params2(a11, b11));

let params3 = (a11, b11) => {
    if(a11 == b11) {
        return a11 * 4;
    }  
    else { 
        return a11 * b11;
    }
}
console.log(params3(a11, b11));


