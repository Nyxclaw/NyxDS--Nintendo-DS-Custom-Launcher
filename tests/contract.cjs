const assert=require('node:assert/strict')
const {spawnSync}=require('node:child_process')
const {readFileSync}=require('node:fs')
const {join,resolve}=require('node:path')
const {names,cases}=require('./fixtures.cjs')

const executable=resolve(process.argv[2])
const source=readFileSync(join(__dirname,'../companion/Companion.html'),'utf8')
 .split('<script>')[1].split('</script>')[0]
const nodes={}
function element(){
 return {value:'',selectedIndex:0,append(){},replaceChildren(){},click(){}}
}
const document={getElementById:id=>nodes[id]??=element(),createElement:element}
let download
const api=new Function('document','URL','setTimeout',source+
 '\nreturn {el,items:()=>games}')(document,{createObjectURL:b=>{download=b}},()=>{})
const {el}=api

function native(paths,data){
 const input=Buffer.concat([Buffer.from(paths.join('\n')+'\n\n'),Buffer.from(data)])
 const p=spawnSync(executable,['--probe'],{input,encoding:'utf8'})
 assert.ifError(p.error)
 assert.equal(p.status,0,p.stderr)
 const [info,flags]=p.stdout.split(/\r?\n/)
 const [reason,line,count]=info.split('\t')
 return [reason,+line,+count,flags]
}
function open(paths){
 const files=paths.map(webkitRelativePath=>({webkitRelativePath,name:webkitRelativePath.split('/').pop()}))
 el('folder').onchange({target:{files}})
}
const restore=file=>el('restore').onchange({target:{files:[file]}})
const flags=games=>games.map(g=>Number(g.star)+''+Number(g.hidden)).join('')

async function main(){
 open(names)
 for(const {name,data,result} of cases){
  const games=names.map(path=>api.items().find(g=>g.path===path))
  for(const g of games)Object.assign(g,{star:false,hidden:true})
  await restore(new Blob([data]))
  const status=el('status').textContent
  const [reason,line,count,expected]=result
  if(line)assert.equal(status,'Catálogo rechazado · Línea '+line+' · '+reason+' · Sin cambios',name)
  else assert.ok(status.endsWith(' · '+count+' coincidencias importadas'),name)
  assert.equal(flags(games),expected,name)
  assert.equal(api.items().length,2)
  assert.deepEqual(native(names,data),result,name)
 }
 // A slow import cannot overwrite a more recent selection.
 const old=restore(new Blob([cases[1].data]))
 await restore(new Blob([cases[3].data]))
 await old
 assert.equal(flags(api.items()),'0001')
 const broken=new ReadableStream({start(c){c.error(new Error('offline'))}})
 await restore({stream:()=>broken})
 assert.match(el('status').textContent,/Error de lectura/)
 assert.equal(flags(api.items()),'0001')

 // Use the actual download handler and compare every flag after crossing languages.
 for(const size of [1,100,1000]){
  api.items().length=0
  const paths=Array.from({length:size},(_,i)=>'Juegos/Acción/Órbita '+String(i).padStart(4,'0')+'.nds')
  open(paths)
  api.items().forEach((g,i)=>Object.assign(g,{star:i%3===0,hidden:i%5===0}))
  el('save').onclick()
  const bytes=Buffer.from(await download.arrayBuffer())
  assert.deepEqual(native(paths,bytes),['OK',0,size,flags(api.items())])
  const expected=flags(api.items())
  for(const g of api.items())Object.assign(g,{star:false,hidden:false})
  await restore(download)
  assert.equal(flags(api.items()),expected)
  const truncated=Buffer.concat([bytes,Buffer.from('Juegos/Fin.nds\t1')])
  assert.deepEqual(native(paths,truncated),['Se esperan tres campos',size+2,0,'01'.repeat(size)])
 }
 console.log('OK: '+cases.length+' fixtures comunes, concurrencia, lectura y exportación de 1, 100 y 1000 juegos')
}
main().catch(e=>{console.error(e);process.exitCode=1})
