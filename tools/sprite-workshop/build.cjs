const fs=require('fs')
const cast=`K01 GreatHelm Flat-topped cylindrical silver helm with cross brace and narrow slit, broad plate shoulders, round shield and longsword
K02 Bascinet Pointed steel skull with projecting houndskull visor, mail neck guard, fitted breastplate and longsword
K03 Armet Rounded polished closed helm with hinged cheeks, fine visor slit, layered shoulders and longsword
K04 KettleHelm Wide flat steel brim shading the face, chainmail, leather belt, wooden shield and spear
K05 Sallet Swept rear helmet tail, narrow eye slit, angular gothic plate, pointed shoulders and longsword
K06 Plumed Closed silver helm with sweeping crimson crest visible from every angle, tournament plate, shield and longsword
K07 Winged Twin short silver temple wings, ornate breastplate, short cape, elegant shield and ceremonial sword
K08 BlackKnight Angular black great helm with glowing red slit, jagged shoulders, torn cape and heavy sword
K09 RoyalKnight Gold crown ridges on closed helm, royal blue cape, heraldic shield and sword
K10 Crusader Flat great helm, pale surcoat with red cross, mail sleeves, kite shield and sword
K11 Horned Two short upturned iron horns, heavy plate boots, reinforced shoulders and battle axe
K12 Fallen Dented helm with broken visor, torn tabard, worn pauldrons and chipped sword
S01 FootSoldier Nasal helmet, mail shirt, round shield and short sword
S02 Spearman Kettle helmet, quilted gambeson, wooden shield and spear
S03 Archer Green hood, leather tunic, longbow and quiver
S04 Crossbowman Steel cap, leather armor and compact wooden crossbow
S05 Captain Plumed steel helm, decorated cuirass, short cape and sword
R01 Rogue Dark hood, concealed face, leather vest and twin daggers
R02 Ranger Forest cloak, travel satchel, leather boots and bow
M01 Wizard Tall pointed hat, white beard, robes and wooden staff
M02 BattleMage Armored robes, metal shoulders and enchanted staff
M03 Cleric Pale hooded robes, pendant and mace
N01 King Gold crown, beard, heavy royal cloak and scepter
N02 Queen Golden tiara, elegant medieval gown and embroidered cape
N03 Blacksmith Leather apron, rolled sleeves, thick beard and hammer
N04 Merchant Cloth cap, layered tunic, coin pouch and backpack
N05 Farmer Straw hat, linen clothing, boots and pitchfork
N06 Villager Plain medieval tunic, cloth trousers and leather shoes`.split('\n')
const moves={
Walk:'Neutral | left step | neutral | right step. Alternate arms naturally and loop in place.',
Idle:'Rest | inhale | shoulders rise one pixel | exhale. Keep feet planted and loop smoothly.',
Attack:'Ready | wind up | strike or release | recover. Archers draw and release, casters cast, unarmed figures shove. Keep the original equipment.',
Block:'Neutral | raise guard | brace | lower guard. Use existing shield, otherwise held item or forearms.',
Damage:'Neutral | impact | slight recoil | recover. Keep the pose readable without effects.'}
fs.mkdirSync('prompts',{recursive:true})
const library=[]
for(const line of cast){
const [id,name,...details]=line.split(' ')
for(const [i,[move,action]] of Object.entries(moves).entries()){
const size=i===2?32:16, file=id+'_'+name+'_'+move
const ref=i?id+'_'+name+'_Walk.png':id==='K01'?'':'K01_GreatHelm_Walk.png'
const prompt=`Create one original medieval fantasy RPG sprite sheet for a Game Boy Color style handheld game.
${name.replace(/([a-z])([A-Z])/g,'$1 $2')} ${id.startsWith('K')?'knight':''} — ${details.join(' ')}.
${i?'Match the supplied walking sheet exactly in costume, palette, handedness and scale.':ref?'Use the supplied knight only for proportions, pixel density, camera and lighting. Follow the new costume description.':'Establish the reference proportions for the series.'}

Top-down three-quarter view. Oversized head, compact body, short legs. Prioritize a distinctive silhouette. Crisp square pixels, dark outline, upper-left highlights. Exactly three opaque colors plus transparent background. Keep clothing and gear identical across all poses.

One square sheet, 4 equal columns by 4 equal rows, 16 frames total. Target ${4*size}x${4*size} logical pixels, ${size}x${size} per cell. ${i===2?'Center the same 16x16 figure in each larger cell with room for motion.':'Fit the entire figure and gear inside each cell.'} Fixed root and foot baseline. No gutters. If enlarged, use uniform integer nearest-neighbor scaling.
Rows from top to bottom face down toward viewer, left, right, up away from viewer.
${move} frames from left to right — ${action}

Avoid anti-aliasing, blur, gradients, 3D, realism, isometric angles, extra limbs, costume changes, duplicate figures per cell, clipping, shifting alignment, visible grid, labels, text, scenery, shadows, particles, blood, borders and watermarks.`
library.push({file,ref,prompt})
fs.writeFileSync('prompts/'+file+'.txt',prompt)
}}
if(library.length!==140||new Set(library.map(x=>x.file)).size!==140)throw Error('inventory')
fs.writeFileSync('Higgsfield.html',`<!doctype html><meta charset=utf-8><meta name="viewport" content="width=device-width, initial-scale=1"><title>Medieval sprite workshop</title>
<style>body{background:#112321;color:#faf0d7;font:17px/1.5 system-ui;max-width:840px;margin:6vh auto;padding:16px}small,b{color:#efbd73}select,button,textarea{font:inherit;padding:12px;border-radius:6px;border:1px solid #60766b;background:#203732;color:inherit;margin:4px 0}button{background:#efbd73;color:#16231d;cursor:pointer;font-weight:bold}textarea{width:100%;box-sizing:border-box;height:45vh;font:15px/1.55 monospace}h1{font: bold 38px Georgia;margin:10px 0}</style>
<small>HIGGSFIELD &nbsp; / &nbsp; 28 CHARACTERS &nbsp; / &nbsp; 140 PROMPTS</small>
<h1>Medieval sprite workshop</h1>
<p>Start with K01 Walk. Approve each character’s walk before making its other poses. Attach the listed reference in Higgsfield.</p>
<select aria-label="Character">${cast.map(x=>'<option>'+x.split(' ').slice(0,2).join(' ')+'</option>').join('')}</select>
<select aria-label="Animation">${Object.keys(moves).map((m,i)=>'<option>A0'+(i+1)+' '+m+'</option>').join('')}</select>
<button>Copy prompt</button><p id="info"></p><textarea aria-label="Prompt" readonly></textarea>
<p>Before import, verify frame sizes, transparency, palette, foot alignment and silhouettes at native scale. Clean up generated pixels as needed.</p>
<script>
const data=${JSON.stringify(library)},[c,a]=document.querySelectorAll('select'),box=document.querySelector('textarea'),btn=document.querySelector('button')
function show(){const x=data[c.selectedIndex*5+a.selectedIndex];box.value=x.prompt;document.querySelector('#info').innerHTML='<b>Save as </b>'+x.file+'.png<br><b>Reference </b>'+(x.ref||'None · master design');btn.textContent='Copy prompt'}
c.onchange=a.onchange=show;show()
btn.onclick=async()=>{try{await navigator.clipboard.writeText(box.value);btn.textContent='Copied'}catch{box.select();btn.textContent='Press Ctrl+C'}}
</script>`)
