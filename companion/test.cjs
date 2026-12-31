const assert=require('node:assert/strict')
const nodes={}
function element(){return {value:'',selectedIndex:0,children:[],append(x){this.children.push(x)},replaceChildren(){this.children=[]},click(){}}}
const document={getElementById:id=>nodes[id]??=element(),createElement:element}
let blob
const URL={createObjectURL:b=>{blob=b}}
const source=require('fs').readFileSync('Companion.html','utf8').split('<script>')[1].split('</script>')[0]
new Function('document','URL','assert','getBlob','setTimeout',source+`
return (async()=>{
const target={files:['Pokémon.NDS','a.sav','Otro.nds',...Array.from({length:1000},(_,i)=>i+'.nds')].map(name=>({name,webkitRelativePath:'Juegos/RPG/'+name}))}
el('folder').onchange({target})
assert.equal(games.length,1002)
assert.equal(el('list').children.length,40)
el('query').value='pokemon';render()
assert.equal(el('list').children.length,1)
const row=el('list').children[0]
row.children[1].onclick();row.children[2].onclick()
assert.equal(el('list').children.length,0)
el('save').onclick()
games=[];el('folder').onchange({target})
await el('restore').onchange({target:{files:[getBlob()]}})
el('view').selectedIndex=2;render()
assert.equal(el('list').children.length,1)
el('list').children[0].children[2].onclick()
el('view').selectedIndex=1;render()
assert.equal(el('list').children[0].children[0].textContent,'Pokémon')
console.log('OK')
})()`)(document,URL,assert,()=>blob,()=>{})
