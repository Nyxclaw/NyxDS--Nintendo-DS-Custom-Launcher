// The JS and C++ tests consume these same bytes, including malformed UTF-8.
const header='NyxDS-v1\tstar\thidden'
const names=['Juegos/A.nds','Juegos/RPG/Pokémon.NDS']
const first=names[0]+'\t1\t0'
const second=names[1]+'\t1\t1'
const prefix=header+'\n'+first+'\n'
const row='Juegos/'+'á'.repeat(504)+'.nds\t1\t0' // 1023 bytes
const cases=[]
function ok(name,data,matched=0,flags='0101'){
 cases.push({name,data,result:['OK',0,matched,flags]})
}
function bad(name,data,error,line=3){
 cases.push({name,data,result:[error,line,0,'0101']})
}
ok('solo cabecera',header)
ok('alfa LF',prefix+second+'\n',2,'1011')
ok('CRLF, acentos y vacías','\r\n'+header+'\r\n\r\n'+second+'\r\n',1,'0111')
ok('última fila sin LF',prefix+names[0]+'\t0\t0',1,'0001')
ok('ausente y diferencias exactas',header+'\nJUEGOS/A.NdS\t1\t1\nJuegos/a.nds\t1\t0\nJuegos/🌙.nds\t0\t0')
ok('límite CRLF',prefix+row.replace('Juegos/','Juegos/Z')+'\r\n',1,'1001')
ok('homónimos',prefix+'Juegos/Otra/A.nds\t0\t1',1,'1001')
bad('vacío','','Cabecera incorrecta',1)
bad('versión',header.replace('v1','v2'),'Cabecera incorrecta',1)
bad('BOM','\ufeff'+header,'Cabecera incorrecta',1)
bad('1025 bytes',prefix+row.replace('Juegos/','Juegos/á'),'Fila de más de 1024 bytes')
bad('error final',prefix+second+'\n\n'+first+' ','Se requiere 0 o 1',5)
bad('CR suelto',prefix+second+'\r','Se requiere 0 o 1')
bad('falta campo',prefix+'Juegos/A.nds\t0','Se esperan tres campos')
bad('campo adicional',prefix+first+'\t0','Se esperan tres campos')
for(const path of ['/Juegos/A.nds','C:/Juegos/A.nds','Juegos/../A.nds','Juegos/./A.nds',
 'Juegos//A.nds','Juegos/a:b.nds','Juegos/a\\b.nds','Juegos/x\0.nds','Juegos/\x7f.nds',
 'Juegos/\u0085.nds','Juegos/a\rb.nds','Juegos/.nds','Otro/A.nds','Juegos/A.nds.sav']){
 bad(JSON.stringify(path),prefix+path+'\t0\t0','Ruta inválida')
}
for(const hex of ['ff','c080','e08080','eda080','f0808080','f4908080','f5808080','e282']){
 bad(hex,Buffer.concat([Buffer.from(prefix+'Juegos/'),Buffer.from(hex,'hex'),Buffer.from('.nds\t1\t0')]),'UTF-8 inválido')
}
module.exports={names,cases}
