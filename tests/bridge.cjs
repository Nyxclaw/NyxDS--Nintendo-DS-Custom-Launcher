// Exercise the portable editor's actual import and download handlers across two boots.
const assert=require('node:assert/strict')
const fs=require('node:fs')
const {join,resolve}=require('node:path')
const {execFileSync}=require('node:child_process')
const root=fs.mkdtempSync(join(require('node:os').tmpdir(),'nyx-transfer-'))
const source=fs.readFileSync(join(__dirname,'../companion/Companion.html'),'utf8')
 .split('<script>')[1].split('</script>')[0]
const nodes={}
function element(){return {value:'',selectedIndex:0,children:[],append(x){this.children.push(x)},replaceChildren(){this.children=[]},click(){}}}
const document={getElementById:id=>nodes[id]??=element(),createElement:element}
let blob
const el=new Function('document','URL','setTimeout',source+'\nreturn el')(document,{createObjectURL:b=>{blob=b}},()=>{})
const run=arg=>execFileSync(resolve(process.argv[2]),[arg],{cwd:root})
const choose=(id,files)=>el(id).onchange({target:{files}})
const exportFile=async()=>{
 el('save').onclick()
 fs.writeFileSync(join(root,'NyxDS/catalog.tsv'),Buffer.from(await blob.arrayBuffer()))
}
async function main(){
 fs.mkdirSync(join(root,'NyxDS'))
 choose('folder',['A.nds','B.nds'].map(name=>({name,webkitRelativePath:'Juegos/'+name})))
 const row=n=>el('list').children[n].children
 row(0)[1].onclick()
 row(1)[2].onclick()
 await exportFile()
 run('--card')
 const path=join(root,'NyxDS/user/overrides.tsv')
 const bytes=fs.readFileSync(path)
 await choose('local',[new Blob([bytes])])
 assert.match(row(0)[0].children[1].textContent,/Sin marcar/)
 await choose('local',[new Blob([bytes.subarray(0,-1)])])
 assert.match(el('note').textContent,/rechazada/)
 assert.match(row(0)[0].children[1].textContent,/Sin marcar/)
 el('view').selectedIndex=2;el('view').onchange()
 row(0)[2].onclick()
 el('view').selectedIndex=0;el('view').onchange()
 row(1)[1].onclick()
 await exportFile()
 run('--reboot')
 assert.deepEqual(fs.readFileSync(path),bytes)
 console.log('PASS: Companion -> DS -> preview -> new export -> reboot')
}
main().catch(e=>{console.error(e);process.exitCode=1}).finally(()=>fs.rmSync(root,{recursive:true}))
