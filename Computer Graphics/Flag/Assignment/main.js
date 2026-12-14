const BLUE = '#024FA2';
const RED = '#ED1C27';

const canvas = document.getElementById('canvas');
const ctx = canvas.getContext("2d", { willReadFrequently: true });

const width_fraction = Math.floor(canvas.width / 33);
const width = width_fraction * 33;
const height = width_fraction * 20;

function drawCircleBresenham(xc, yc, r) {
  xc = Math.round(xc); yc = Math.round(yc);
  let x = 0;
  let y = r;
  let d = 3 - 2 * r;
  ctx.strokeStyle = "white";
  while (x <= y) {
    ctx.strokeRect(xc + x, yc + y, 1, 1);
    ctx.strokeRect(xc - x, yc + y, 1, 1);
    ctx.strokeRect(xc + x, yc - y, 1, 1);
    ctx.strokeRect(xc - x, yc - y, 1, 1);
    ctx.strokeRect(xc + y, yc + x, 1, 1);
    ctx.strokeRect(xc - y, yc + x, 1, 1);
    ctx.strokeRect(xc + y, yc - x, 1, 1);
    ctx.strokeRect(xc - y, yc - x, 1, 1);
    if (d < 0) {
      d += 4 * x + 6;
    } else {
      d += 4 * (x - y) + 10;
      y--;
    }
    x++;
  }
}
drawCircleBresenham(100, 100, 50);

function floodFill(x, y, color){
    x = Math.round(x); y = Math.round(y);
    const imgData = ctx.getImageData(0, 0, width, height);
    const data = imgData.data;

    const setPixel = (idx, rgb) => {
        data[idx] = rgb[0];
        data[idx + 1] = rgb[1];
        data[idx + 2] = rgb[2];
        data[idx + 3] = 255;
    };

    const matches = (index, color) => {
        return data[index] === color[0] && data[index + 1] === color[1] && data[index + 2] === color[2] && data[index + 3] === color[3];
    }

    const stack = [[x, y]];
    while(stack.length > 0){
        const [x, y] = stack.pop();
        if(x < 0 || y < 0 || x >= width || y >= height) continue;
        const index = (y * width + x) * 4;
        if(!matches(index, color)){
            setPixel(index, color);
            stack.push([x+1, y], [x-1, y], [x, y+1], [x, y-1]);
        }
    }
    ctx.putImageData(imgData, 0,0);
  }
  
function drawStar(cx, cy, R, color) {
  const edges = [];
  for (let i = 0; i < 5; i++) {
    const angle = -Math.PI / 2 + (i * 2 * Math.PI) / 5;
    edges.push([
      cx + R * Math.cos(angle),
      cy + R * Math.sin(angle)
    ]);
  }
  
  ctx.beginPath();
  ctx.moveTo(edges[0][0], edges[0][1]);
  for (let i = 0; i < 5; i ++) {
    const [x, y] = edges[((i + 1) * 2) % 5];
    ctx.lineTo(x, y);
  }
  ctx.closePath();
  ctx.fillStyle = color;
  ctx.fill();
}


ctx.fillStyle = BLUE;
// Draw the blue lines
const blue_height = height / 5;
ctx.fillRect(0, 0, width, blue_height);
ctx.fillRect(0, 4 * height / 5, width, blue_height);

// Draw the big red board
const white_height = height / 20;
const red_height = height / 2;
ctx.fillStyle = RED;
ctx.fillRect(0, blue_height + white_height, width, red_height);

// Draw white circle
ctx.fillStyle = 'white';
const circleCenterW = width / 3;
const circleCenterH = height / 2;
const radius = height / 5;
drawCircleBresenham(circleCenterW, circleCenterH, radius);
floodFill(circleCenterW, circleCenterH, [255, 255, 255, 255]);

// Draw the star
const starRadius = radius - Math.floor(height / 40);
drawStar(circleCenterW, circleCenterH, starRadius, RED);