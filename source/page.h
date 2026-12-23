#pragma once
static const char PAGE[] = R"HTML(<!doctype html><html lang="tr"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="apple-mobile-web-app-capable" content="yes"><title>Dread Harita</title>
<style>html,body{margin:0;height:100%;background:#05080f;color:#cfe;font:14px -apple-system,sans-serif}
canvas{width:100%;height:100%;display:block;touch-action:none}
#s{position:fixed;left:12px;top:12px}#z{position:fixed;right:12px;bottom:12px}
button{font-size:20px;padding:8px 16px;margin-left:6px;background:#123;color:#cfe;border:1px solid #356;border-radius:8px}</style></head><body>
<canvas id="c"></canvas><div id="s">Bağlanıyor...</div>
<div id="z"><button onclick="zoom*=1.3">+</button><button onclick="zoom/=1.3">−</button></div>
<script>
const W=650,H=300,c=document.getElementById('c'),g=c.getContext('2d'),s=document.getElementById('s');
const off=document.createElement('canvas');off.width=W;off.height=H;const o=off.getContext('2d');
let zoom=8,st={},area='';
function draw(){c.width=innerWidth;c.height=innerHeight;g.imageSmoothingEnabled=false;
 if(!st.ok)return;const k=zoom,x=c.width/2-st.col*k,y=c.height/2-(H-st.row)*k;
 g.drawImage(off,x,y,W*k,H*k);g.fillStyle='#ffb020';g.beginPath();
 g.arc(c.width/2,c.height/2,Math.max(5,k*.6),0,7);g.fill();}
async function state(){try{st=await(await fetch('/state',{cache:'no-store'})).json();
 if(st.area!==area){area=st.area;o.clearRect(0,0,W,H);}
 s.textContent=st.ok?`${st.area}  x=${st.x.toFixed(0)}  y=${st.y.toFixed(0)}`+(st.build?'':'  (sürüm uyuşmuyor!)'):st.msg;
 draw();}catch(e){s.textContent='Switch bağlantısı yok';}setTimeout(state,200);}
async function map(){try{const b=new Uint8Array(await(await fetch('/map',{cache:'no-store'})).arrayBuffer());
 const im=o.createImageData(W,H);let i=0;
 for(let p=0;p+2<b.length;p+=3){let n=b[p]|b[p+1]<<8;const v=b[p+2];
  while(n--&&i<W*H){const col=i%W,row=H-1-(i/W|0),q=(row*W+col)*4;
   if(v){im.data.set(v==2?[60,140,255,255]:[40,60,100,255],q);}i++;}}
 o.putImageData(im,0,0);}catch(e){}setTimeout(map,1500);}
state();map();
</script></body></html>)HTML";
