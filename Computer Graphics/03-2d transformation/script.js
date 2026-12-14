const canvas = document.getElementById("canvas");
const ctx = canvas.getContext("2d");

let points = [
  { x: 200, y: 150 },
  { x: 300, y: 150 },
  { x: 250, y: 50 },
];

function drawTriangle(points, color = "black") {
  ctx.clearRect(0, 0, canvas.width, canvas.height);
  ctx.beginPath();
  points.forEach(point => {
    if(points[0] != point) ctx.lineTo(point.x, point.y);
  });
  ctx.moveTo(points[0].x, points[0].y);
  ctx.lineTo(points[1].x, points[1].y);
  ctx.lineTo(points[2].x, points[2].y);
  ctx.closePath();
  ctx.strokeStyle = color;
  ctx.stroke();
}

drawTriangle(points);

//> translation
// setTimeout(() => {
//   points = points.map((point) => ({
//     x: point.x + 100,
//     y: point.y + 50,
//   }));
//   drawTriangle(points, "blue");
// }, 1000);

// //> scaling without pivot
// setTimeout(() => {
//   points = points.map((point) => ({
//     x: point.x * 1.5,
//     y: point.y * 1.5,
//   }));
//   drawTriangle(points, "blue");
// }, 1000);

//> scaling with pivot
// setTimeout(() => {
//   const pivot = { x: 250, y: 50 };
//   points = points.map((point) => ({
//     x: pivot.x + (point.x - pivot.x) * 1.5,
//     y: pivot.y + (point.y - pivot.y) * 1.5,
//   }));
//   drawTriangle(points, "green");
// }, 1000);

//> rotation without pivot
// setTimeout(() => {
//   const angle = 45;
//   const radians = (Math.PI / 180) * angle;
//   points = points.map((point) => ({
//     x: point.x * Math.cos(radians) - point.y * Math.sin(radians),
//     y: point.x * Math.sin(radians) + point.y * Math.cos(radians),
//   }));
//   drawTriangle(points, "orange");
// }, 1000);

//> rotation with pivot
// setTimeout(() => {
//   const pivot = { x: 250, y: 150 };
//   const angle = 90;
//   const radians = (Math.PI / 180) * angle;
//   points = points.map((point) => ({
//     x:
//       pivot.x +
//       (point.x - pivot.x) * Math.cos(radians) -
//       (point.y - pivot.y) * Math.sin(radians),
//     y:
//       pivot.y +
//       (point.x - pivot.x) * Math.sin(radians) +
//       (point.y - pivot.y) * Math.cos(radians),
//   }));
//   drawTriangle(points, "purple");
// }, 1000);

//> shearing without pivot
// setTimeout(() => {
//   const shx = 0.5,
//     shy = 0.5;
//   points = points.map((point) => ({
//     x: point.x + point.y * shx,
//     y: point.y + point.x * shy,
//   }));
//   drawTriangle(points, "cyan");
// }, 1000);

//> shearing with pivot
// setTimeout(() => {
//   const pivot = { x: 250, y: 150 };
//   const shx = 0.5,
//     shy = 0.5;
//   points = points.map((point) => ({
//     x: point.x + (point.y - pivot.y) * shx,
//     y: point.y + (point.x - pivot.x) * shy,
//   }));
//   drawTriangle(points, "magenta");
// }, 1000);

//> mirroring without pivot
// setTimeout(() => {
//   points = points.map((point) => ({
//     x: point.x,
//     y: -point.y,
//   }));
//   drawTriangle(points, "red");
// }, 1000);

//> mirroring with pivot
// setTimeout(() => {
//   const pivot = { x: 250, y: 150 };
//   points = points.map((point) => ({
//     x: point.x,
//     y: pivot.y - (point.y - pivot.y),
//   }));
//   drawTriangle(points, "yellow");
// }, 1000);
