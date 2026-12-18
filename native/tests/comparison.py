"""Generate a portable, offline side-by-side comparison from existing test captures."""
from pathlib import Path
import base64, json,sys
flow,run,menu,levels,gallery,preview,output=map(Path,sys.argv[1:])
def inline(file):
 assert file.stat().st_size>1000
 return 'data:image/'+file.suffix[1:]+';base64,'+base64.b64encode(file.read_bytes()).decode('ascii')
def native(n):return gallery/f'gallery-{n}.png'
pairs=[]
def row(group,name,a,b,note):
 pairs.append([group,name,inline(a) if a else '',inline(b),note])
for name,n in [('Menú principal',1),('Número de jugadores',2),('Elección de sabor',3),('Selección de nivel',4),('Primera ayuda',5),('Inicio de partida',6),('Movimiento a la izquierda',9),('Crear hielo',10),('Romper hielo',11),('Cruce con el enemigo',12),('Giro hacia arriba',13),('Introducción',8),('Portada',0)]:
 row('Recorrido a 1080p',name,flow/f'full{n}.png',run/f'full{n}.png','Mismos clics y pulsaciones en dos ejecuciones independientes. Los tiempos se midieron con el reloj del sistema. Las animaciones pueden estar en fases distintas.')
for n,label in [(24,'Portada'),(34,'Menú principal'),(44,'Jugadores'),(55,'Sabor · 1 jugador'),(65,'Sabor · 2 jugadores'),(75,'Niveles'),(85,'Puntuaciones'),(115,'Créditos'),(1,'Pausa')]+[(105+i,f'Ayuda {i+1}')for i in range(5)]+[(11+i,f'Tutorial {i+1}') for i in range(4)]:
 row('Interfaz',label,menu/f'full{ {24:921,34:934}.get(n,n)}.png',native(n),'Capturas de 978 × 550. El port reutiliza capas gráficas del original. La nieve, los brillos y las demostraciones avanzan de forma independiente.')
for i in range(1,41):
 row('Mapas',f'Nivel {i:02d}',levels/f'original-{i}.png',native(f'map-{i}'),'Para cargar el mapa en el SWF de prueba se intercambió su XML con el del nivel 1. Por eso el rótulo de la izquierda dice LEVEL 1. El port muestra el paso 89. Las decisiones aleatorias y los tiempos de captura pueden variar.')
for n,label in [(95,'Puntuaciones sin conexión'),(15,'Baldosas calientes'),(19,'Hogueras'),(23,'Flechas'),(27,'Bloques invisibles'),(31,'Victoria'),(41,'Derrota'),(51,'Gana el jugador 1'),(61,'Gana el jugador 2'),(71,'Empate'),(135,'Final')]:
 row('Otras pantallas del port',label,None,native(n),'Estado preparado en la prueba de interfaz. Los valores del marcador son de prueba. No se dispone de una captura equivalente fiable del SWF.')
for name,filename in [('Menú','title'),('Elección de sabor','choice'),('Partida','play'),('Muerte en la hoguera','death'),('Reinicio con chocolate','restart')]:
 row('Animaciones del port',name,None,preview/(filename+'.webp'),'Fotogramas del renderizador nativo. La muestra guarda 30 imágenes por segundo y no mide la velocidad de presentación del ejecutable.')
for name,filename in [('Continue del tutorial','continue'),('Hielo sobre fuego','fire'),('Vista amplia del nivel 36','Panoramica')]:
 row('Correcciones',name,None,preview/(filename+'.png'),'Captura del port. El caso del fuego coloca al jugador en la fila de baldosas del nivel 8 para comprobar las sombras.')
output.write_text("""<!doctype html><html lang="es"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Bad Ice Cream · Comparación visual</title>
<style>
*{box-sizing:border-box}body{margin:0 auto;background:#101921;color:#eaf5fa;font:16px/1.5 system-ui,sans-serif;max-width:2100px;padding:3vw}
h1{font-size:clamp(24px,3vw,38px);letter-spacing:-.03em;margin:0 0 .7em}button,select{font:inherit;background:#20313e;color:inherit;border:1px solid #506172;padding:.6em .9em;border-radius:6px;max-width:100%;cursor:pointer}
nav,.pair{display:flex;gap:12px;flex-wrap:wrap;align-items:center}figure{margin:20px 0 0;flex:1 1 43%;min-width:min(100%,460px)}figcaption{padding:8px 0;color:#9ae3ff;font-weight:600}img{width:100%;display:block;image-rendering:pixelated}p{color:#b5c8d6;max-width:90ch}.solo{max-width:1150px}.off{display:none}output{color:#9ae3ff}button:hover{background:#324a5a}
</style><main><h1>Bad Ice Cream · Comparación visual</h1>
<nav><select id="group" aria-label="Grupo"></select><button id="prev" aria-label="Anterior">←</button><select id="item" aria-label="Captura"></select><button id="next" aria-label="Siguiente">→</button><output id="count"></output></nav>
<section class="pair"><figure id="a"><figcaption>SWF de referencia</figcaption><img id="left" alt="Referencia"></figure><figure id="b"><figcaption>C++ y SDL3</figcaption><img id="right" alt="Port nativo"></figure></section>
<p id="note"></p></main><script>
const data="""+json.dumps(pairs,ensure_ascii=False)+""";
const el=id=>document.getElementById(id);
for(const g of new Set(data.map(r=>r[0])))el('group').add(new Option(g,g));
let entries;
function render(i){
 i=(+i+entries.length)%entries.length;
 el('item').value=i;const r=entries[i];el('a').className=r[2]?'':'off';el('b').className=r[2]?'':'solo';
 if(r[2])el('left').src=r[2];el('right').src=r[3];el('note').textContent=r[4];el('count').textContent=(i+1)+' / '+entries.length;
}
function choose(){
 entries=data.filter(r=>r[0]===el('group').value);
 el('item').replaceChildren();entries.forEach((r,i)=>el('item').add(new Option(r[1],i)));render(0);
}
el('group').onchange=choose;el('item').onchange=()=>render(el('item').value);
el('prev').onclick=()=>render(+el('item').value-1);el('next').onclick=()=>render(+el('item').value+1);
document.onkeydown=e=>{if(e.target.nodeName!=='SELECT'&&['ArrowLeft','ArrowRight'].includes(e.key))render(+el('item').value+(e.key==='ArrowLeft'?-1:1))};
choose();</script></html>""")
print(len(pairs),'states',output.stat().st_size,'bytes')
