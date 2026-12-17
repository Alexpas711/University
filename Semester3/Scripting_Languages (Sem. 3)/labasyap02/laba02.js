/* 1 */
function basicOperation (operation, value1, value2) {
    if(operation == "+") {
        return value2 + value1;
    }
    if(operation == "-") {
        return value2 - value1;
    }
    if(operation == "*") {
        return value2 * value1;
    }
    if(operation == "/") {
        return value2 / value1;
    }
}

alert(basicOperation('+', 10, 5));
alert(basicOperation('-', 10, 5));
alert(basicOperation('*', 10, 5));
alert(basicOperation('/', 10, 5));
/* 2 */
let cube = function(n) {
    let sum = 0;
    for (let i = 1; i <= n; i++) {
        sum += i * i * i;
    }
    return sum;
}
alert(cube(5));
/* 3 */
function array(arr) {
    let sum1 = 0;
    for(let i1 = 0; i1 < arr.length; i1++) {
        sum1 += arr[i1]; 
    }
    return sum1/arr.length;
}

alert(array([1, 2, 3, 4, 5]));
/* 4 */
function reverse(str) {
    let ReverseStr = "";
    for(let i2 = str.length - 1; i2 >= 0; i2--) {
        if('A' <= str[i2] && str[i2] <= 'z') {
            ReverseStr += str[i2];
        }
    }
    return ReverseStr;
}
alert(reverse("JavaScr53э? ipt"));
/*  */
let arrr = (arr11) => {
    let sumarr = 0;
    for(let r = 0; r < arr11.length; r++) {
        sumarr += arr11[r];
    }
    return sumarr/arr11.length;
}
alert(arrr([1, 2, 3, 4, 5]));
/* 5 */
function string(n1, strfit) {
    let ResultStr = "";
    for (let i3 = 0; i3 < n1; i3++) {
        ResultStr += strfit;
    }
    return ResultStr;
}
alert(string(5, " FIT"));
/* 6 */
function TwoArray(arr1, arr2) {
    let arr3 = [];
    for(let size1 = 0; size1 < arr1.length; size1++) {
        if(!arr2.includes(arr1[size1])) {
            arr3.push(arr1[size1]);
        }
    }    
    return arr3;
}
alert(TwoArray([" string1", " string2", " string3"], [" string1", " string3", " string4"]));