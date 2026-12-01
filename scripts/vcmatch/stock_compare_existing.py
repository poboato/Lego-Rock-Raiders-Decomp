#!/usr/bin/env python3
"""Compare the latest already-built VC5 objects against stock LegoRR.exe via cross-build maps.

This does not compile or modify source. Only mapped functions are compared; unresolved
function/data relocations remain failures. The project verifier itself still targets the reference build.
"""
import collections, csv, json, os, re, sys
from pathlib import Path
import argparse
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
sys.path.insert(0,str(HERE))
import binfmt, vcmatch

BASE=ROOT/'build/vcmatch/msvc'
OUT=ROOT/'build/vcmatch/stock'
MAPDIR=ROOT/'tables'
STOCK=ROOT/'bin/LegoRR.exe'
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--explore-low-confidence',action='store_true',help='compare only additional one-to-one low-confidence map candidates; write to a separate exploratory directory')
parser.add_argument('--explore-unanchored',action='store_true',help='compare unique high/medium candidates from the pre-callgraph map against currently unmapped stock bodies; write to a separate exploratory directory')
parser.add_argument('--without-source-data-symbols',action='store_true',help='ignore inferred unique-literal aliases when producing the baseline for their generator')
args=parser.parse_args()
if args.explore_low_confidence:
    OUT=ROOT/'build/vcmatch/stock-exploratory'
elif args.explore_unanchored:
    OUT=ROOT/'build/vcmatch/stock-exploratory-unanchored'
OUT.mkdir(parents=True,exist_ok=True)
vcmatch.TSRC=str(BASE/'src')
open_names=vcmatch.Names()
original=vcmatch.Names()
pe=binfmt.PE(str(STOCK))
if True:
    # the reference exe is optional: only its section layout is used, read from the address table.
    class _Layout: pass
    open_pe=_Layout(); open_pe.image_base=0x400000
    open_pe.sections=[(r['name'],int(r['virtual_address'],16)-open_pe.image_base,int(r['virtual_size'],16),0,0)
                      for r in csv.DictReader((MAPDIR/'reference-exe-sections.tsv').open(),delimiter='\t')]

# Conservative function map: exclude fuzzy low-confidence candidates.
source_rows=list(csv.DictReader((MAPDIR/'source-function-map.tsv').open(),delimiter='\t'))
manual_rows=list(csv.DictReader((MAPDIR/'stock-compare-function-overrides.tsv').open(),delimiter='\t'))
exclusion_path=MAPDIR/'stock-compare-function-exclusions.tsv'
excluded_rows=list(csv.DictReader(exclusion_path.open(),delimiter='\t')) if exclusion_path.exists() else []
excluded_pairs={(r['function'],int(r['open_addr'],16),int(r['stock_addr'],16)) for r in excluded_rows}
excluded_open={oa for _,oa,_ in excluded_pairs}
allowed={'high','medium','callgraph','caller-single','anchored','override'}
if args.explore_low_confidence:
    # Keep low-confidence hypotheses out of the authoritative baseline unless
    # they are one-to-one in both address spaces. Exact byte matches then
    # independently confirm a hypothesis; failures remain exploratory only.
    counts_open=collections.Counter(r['open_addr'] for r in source_rows if r['confidence']=='low' and r['stock_addr'])
    counts_stock=collections.Counter(r['stock_addr'] for r in source_rows if r['confidence']=='low' and r['stock_addr'])
    allowed.add('low')
    low_pairs={(r['open_addr'],r['stock_addr']) for r in source_rows if r['confidence']=='low' and r['stock_addr'] and counts_open[r['open_addr']]==1 and counts_stock[r['stock_addr']]==1}
else:
    low_pairs=set()
func_by_qual={}; func_by_open={};
for r in source_rows:
    if r['confidence'] not in allowed or not r['stock_addr']: continue
    if r['confidence']=='low' and (r['open_addr'],r['stock_addr']) not in low_pairs: continue
    oa=int(r['open_addr'],16); sa=int(r['stock_addr'],16)
    if (r['function'],oa,sa) in excluded_pairs: continue
    func_by_qual.setdefault(r['function'],sa)
    func_by_open[oa]=sa
for r in manual_rows:
    if r['confidence'] not in allowed: continue
    oa=int(r['open_addr'],16); sa=int(r['stock_addr'],16)
    func_by_qual[r['function']]=sa
    func_by_open[oa]=sa
# Stock bodies Ghidra's stock inventory missed, each replayed from both executables'
# bytes by stock_crossbuild_inventory.py --check (see that script for the evidence rule).
crossbuild_rows=list(csv.DictReader((MAPDIR/'stock-crossbuild-function-map.tsv').open(),delimiter='\t'))
for r in crossbuild_rows:
    oa=int(r['open_addr'],16); sa=int(r['stock_addr'],16)
    func_by_qual.setdefault(r['function'],sa)
    func_by_open.setdefault(oa,sa)

if args.explore_unanchored:
    unanchored=list(csv.DictReader((MAPDIR/'source-function-map-unanchored.tsv').open(),delimiter='\t'))
    open_counts=collections.Counter(r['open_addr'] for r in unanchored if r['stock_addr'])
    stock_counts=collections.Counter(r['stock_addr'] for r in unanchored if r['stock_addr'])
    baseline={r['address']:r for r in csv.DictReader((OUT.parent/'stock/results.tsv').open(),delimiter='\t')}
    for r in unanchored:
        if r['confidence'] not in ('high','medium') or not r['stock_addr']:
            continue
        if open_counts[r['open_addr']] != 1 or stock_counts[r['stock_addr']] != 1:
            continue
        if baseline.get(r['stock_addr'],{}).get('status') != 'unmapped':
            continue
        func_by_qual[r['function']]=int(r['stock_addr'],16)
        func_by_open[int(r['open_addr'],16)]=int(r['stock_addr'],16)

# Data correspondence: every direct-memory pair observed so far has the same -0x1000 delta.
data_rows=list(csv.DictReader((MAPDIR/'data-map.tsv').open(),delimiter='\t'))
data_by_open={int(r['open_addr'],16):int(r['stock_addr'],16) for r in data_rows if r['confidence'] in ('high','medium')}
# Address-only aliases (notably the legacy memory wrappers) can refer to
# the reference build functions that have no source name in source-function-map.tsv.
# Admit only mutual address-map pairs here. These may be call-graph anchored
# rather than byte-similarity anchored; the object comparator still requires
# each actual callsite relocation to equal the stock target before any bytes
# can count as exact.
instruction_map_rows=list(csv.DictReader((MAPDIR/'function-map-callgraph.tsv').open(),delimiter='\t'))
instruction_func_by_open={int(r['open_addr'],16):int(r['stock_addr'],16)
                          for r in instruction_map_rows
                          if r['mutual']=='1' and int(r['open_addr'],16) not in excluded_open}
raw_code_aliases = {int(r['open_addr'],16): int(r['stock_addr'],16)
                    for r in csv.DictReader((MAPDIR/'stock-raw-address-overrides.tsv').open(),delimiter='\t')}

def section_is_data(image,va):
    rva=va-image.image_base
    for name,base,size,raw,rawsize in image.sections:
        if base<=rva<base+size: return name.lower()!='.text'
    return False

def map_open_address(addr):
    if addr in func_by_open: return func_by_open[addr]
    if addr in instruction_func_by_open: return instruction_func_by_open[addr]
    if addr in data_by_open: return data_by_open[addr]
    if addr in raw_code_aliases: return raw_code_aliases[addr]
    if section_is_data(open_pe,addr):
        cand=addr-0x1000
        if section_is_data(pe,cand): return cand
    return None

# Rebuild Names tables in the stock address space. This makes both comparisons and
# relocation resolution fail closed when a cross-build function mapping is unavailable.
stock_sizes={}; stock_names={}
for r in csv.DictReader((MAPDIR/'functions.tsv').open(),delimiter='\t'):
    a=int(r['address'],16); stock_sizes[a]=(r['name'],int(r['size'])); stock_names[r['name']]=a
for r in csv.DictReader((MAPDIR/'stock-compare-function-inventory.tsv').open(),delimiter='\t'):
    a=int(r['address'],16); stock_sizes[a]=(r['name'],int(r['size'])); stock_names[r['name']]=a
for r in crossbuild_rows:
    a=int(r['stock_addr'],16); stock_sizes.setdefault(a,(r['function'],int(r['size']))); stock_names.setdefault(r['function'],a)
original.func_addr=func_by_qual
original.addr_func={}
for r in source_rows:
    if r['confidence'] in allowed and r['stock_addr'] and (r['function'],int(r['open_addr'],16),int(r['stock_addr'],16)) not in excluded_pairs:
        original.addr_func.setdefault(int(r['stock_addr'],16),r['function'])
for r in manual_rows:
    if r['confidence'] in allowed:
        original.addr_func[int(r['stock_addr'],16)]=r['function']
for r in crossbuild_rows:
    original.addr_func.setdefault(int(r['stock_addr'],16),r['function'])
# Some compiled call targets have source names but were omitted from the
# conservative source-function map. Resolve those names through the mutual
# instruction map; mismatched or uncertain callsites remain reloc-diffs.
for qual,open_addr in open_names.func_addr.items():
    stock_addr=map_open_address(open_addr)
    if stock_addr is not None:
        original.func_addr.setdefault(qual,stock_addr)
        original.addr_func.setdefault(stock_addr,qual)
# One-to-one low-confidence pairs may help resolve a referenced function, but
# they do not enter func_by_qual (the target-function map). They affect a
# strict match only when the encoded stock callsite independently agrees.
low_rows=[r for r in source_rows if r['confidence']=='low' and r['stock_addr']]
low_open_counts=collections.Counter(r['open_addr'] for r in low_rows)
low_stock_counts=collections.Counter(r['stock_addr'] for r in low_rows)
for r in low_rows:
    if (r['function'],int(r['open_addr'],16),int(r['stock_addr'],16)) not in excluded_pairs and low_open_counts[r['open_addr']]==1 and low_stock_counts[r['stock_addr']]==1:
        original.func_addr.setdefault(r['function'],int(r['stock_addr'],16))
original.by_base=collections.defaultdict(set)
for q,a in func_by_qual.items(): original.by_base[q.split('::')[-1]].add(a)
original.ghidra={a:v for a,v in stock_sizes.items()}
original.ghidra_by_name=stock_names
# The stock disassembly often leaves statically linked CRT routines as
# FUN_<address>, while the reference build's analysis identifies them by name. Carry over
# those names only through a mutual address-map pair.
for name,open_addr in open_names.ghidra_by_name.items():
    stock_addr=map_open_address(open_addr)
    if stock_addr is not None:
        original.ghidra_by_name.setdefault(name,stock_addr)
# translate.py emits calls to raw addresses as synthetic `vcm_XXXXXXXX` symbols.
# Names.resolve normally returns that reference VA unchanged; against the stock
# executable it must pass through the cross-build address map first.
_resolve_open_address=original.resolve
def stock_resolve(qual):
    vm=re.search(r"(?:^|::)vcm_([0-9a-f]{8})$", qual)
    if vm:
        return map_open_address(vcmatch.reference_of(int(vm.group(1),16)))
    return _resolve_open_address(qual)
original.resolve=stock_resolve
reference_aliases = {}
archive_data_reference_aliases = {}
for r in csv.DictReader((MAPDIR/'stock-callsite-reference-overrides.tsv').open(),delimiter='\t'):
    reference_aliases[(int(r['stock_caller_addr'],16), int(r['reloc_offset'],16), r['function'])] = int(r['stock_target_addr'],16)
def stock_resolve_reference(qual, caller_addr, reloc_offset):
    key=(caller_addr,reloc_offset,qual)
    if key in reference_aliases:
        return reference_aliases[key]
    if key in archive_data_reference_aliases:
        return archive_data_reference_aliases[key]
    return stock_resolve(qual)
original.resolve_reference=stock_resolve_reference
original.data_addr={}
for name,oa in open_names.data_addr.items():
    sa=map_open_address(oa)
    if sa is not None: original.data_addr[name]=sa
# Globals the source defines in their modules, at their disc addresses (tables/global-addresses.tsv).
for row in csv.DictReader((MAPDIR/'global-addresses.tsv').open(),delimiter='\t'):
    original.data_addr[row['name']]=int(row['legorr_addr'],16)
    original.data_addr.setdefault(row['c_name'],int(row['legorr_addr'],16))
original.archive_data_addr={}
source_data_callsite_aliases={}
archive_data_callsite_aliases={}
if not args.without_source_data_symbols:
    source_data_path=MAPDIR/'stock-source-data-symbol-map.tsv'
    if source_data_path.exists():
        for row in csv.DictReader(source_data_path.open(),delimiter='\t'):
            address=int(row['stock_addr'],16)
            if row['symbol'] in original.archive_data_addr and original.archive_data_addr[row['symbol']] != address:
                original.archive_data_addr.pop(row['symbol'],None)
            else:
                original.archive_data_addr[row['symbol']]=address
    source_callsite_path=MAPDIR/'stock-source-data-callsite-overrides.tsv'
    if source_callsite_path.exists():
        for row in csv.DictReader(source_callsite_path.open(),delimiter='\t'):
            key=(int(row['stock_caller_addr'],16),int(row['reloc_offset'],16),row['symbol'])
            address=int(row['stock_target_addr'],16)
            if key in source_data_callsite_aliases and source_data_callsite_aliases[key]!=address:
                source_data_callsite_aliases.pop(key,None)
            else:
                source_data_callsite_aliases[key]=address
    archive_callsite_path=MAPDIR/'stock-archive-data-callsite-overrides.tsv'
    if archive_callsite_path.exists():
        for row in csv.DictReader(archive_callsite_path.open(),delimiter='\t'):
            resolve_name=row.get('resolve_name') or row['symbol']
            key=(int(row['stock_caller_addr'],16),int(row['reloc_offset'],16),resolve_name)
            address=int(row['stock_symbol_addr'],16)
            if key in archive_data_callsite_aliases and archive_data_callsite_aliases[key]!=address:
                raise SystemExit(f"conflicting archive data callsite alias at {key[0]:08x}+{key[1]:x}")
            archive_data_callsite_aliases[key]=address
            if row.get('reference_kind') in ('undefined-data','undefined-function','defined-function',
                                             'defined-literal','defined-zero-fill',
                                             'defined-relocatable-data'):
                archive_data_reference_aliases[key]=address
    # Class vftables have address-bearing method slots, so content-only literal
    # inference cannot resolve their symbols. Admit only explicit slot maps; the
    # stock audit consistency checker independently replays each COFF slot.
    vtable_path=MAPDIR/'stock-vftable-data-map.tsv'
    if vtable_path.exists():
        for row in csv.DictReader(vtable_path.open(),delimiter='\t'):
            address=int(row['stock_addr'],16)
            prior=original.archive_data_addr.get(row['symbol'])
            if prior is not None and prior != address:
                raise SystemExit(f"conflicting vftable address for {row['symbol']}")
            original.archive_data_addr[row['symbol']]=address
def stock_resolve_data_reference(qual, caller_addr, reloc_offset):
    key=(caller_addr,reloc_offset,qual)
    return archive_data_callsite_aliases.get(key,source_data_callsite_aliases.get(key))
original.resolve_data_reference=stock_resolve_data_reference

def stock_runtime_alias(base):
    # Resolve CRT helpers/GUIDs once in the reference build's namespace, then translate the result.
    # Never silently use an unconverted reference VA against stock.
    if base.lstrip('_').lower() == 'qsort':
        return 0x0048DE20  # statically linked MSVCRT qsort in the stock executable
    if base.lstrip('_').lower() == 'operator_delete':
        return 0x0045DAF0  # helper called by stock deleting-destructor thunks
    addr=open_names.runtime_alias(base)
    return map_open_address(addr) if addr is not None else None
original.runtime_alias=stock_runtime_alias

exact_pairs=collections.defaultdict(list)
for row in csv.DictReader((MAPDIR/'stock-exact-search-map.tsv').open(),delimiter='\t'):
    exact_pairs[row['function']].append(int(row['stock_addr'],16))
build=json.load(open(BASE/'build.json'))
imports_by_name={}
for va,full in pe.imports.items(): imports_by_name.setdefault(full.split('!')[1],va)
results={}
processed=0
for mod,item in build.items():
    if not item.get('obj'): continue
    coff=binfmt.Coff(item['obj'])
    syms=list(coff.symbols.values())
    dem={s.name:vcmatch.msvc_demangle(s.name) for s in syms}
    for sym,sec in coff.defined_functions():
        qual=dem.get(sym.name)
        if not qual: continue
        addr=func_by_qual.get(qual)
        # A mapped address can be useful to resolve a callsite even when
        # Ghidra did not establish an inventory body boundary there. Do not
        # add such zero-sized targets to the stock function ledger.
        # plus stock bodies the exact-search map pairs with this function (tables/stock-exact-search-map.tsv)
        targets=([addr] if addr is not None and addr in stock_sizes else [])+[a for a in exact_pairs.get(qual,[]) if a!=addr and a in stock_sizes]
        for addr in targets:
            res=vcmatch.compare_function(addr,sym,sec,coff,dem,original,pe,imports_by_name)
            processed+=1
            if processed%500==0: print(f'compared {processed} object functions',flush=True)
            status=res['status']
            if addr not in results or {'match':0,'match-data':1,'reloc-diff':2,'diff':3,'missing':4,'nocompile':5}.get(status,9) < {'match':0,'match-data':1,'reloc-diff':2,'diff':3,'missing':4,'nocompile':5}.get(results[addr]['status'],9):
                results[addr]={'status':status,'name':qual,'module':mod,'size':res.get('size'),'exe_size':res.get('exe_size'),'byte_matches':res.get('byte_matches',0),'byte_total':res.get('byte_total',res.get('exe_size',0)),'first_diff':res.get('first_diff',''),'diff_bytes':res.get('diff_bytes',''),'detail':'; '.join(res.get('relocs',[]) or res.get('notes',[]))}
    c=item.get('c')
    if c and c.get('obj'):
        ccoff=binfmt.Coff(c['obj'])
        csyms=list(ccoff.symbols.values())
        cdem={s.name:vcmatch.msvc_demangle(s.name) for s in csyms}
        cfuncs=vcmatch.sidecar_functions(mod)
        for sym,sec in ccoff.defined_functions():
            open_addr=cfuncs.get(cdem.get(sym.name))
            addr=map_open_address(open_addr) if open_addr is not None else None
            if addr is None or addr not in stock_sizes: continue
            qual=next((r['function'] for r in source_rows if r['stock_addr'] and int(r['open_addr'],16)==open_addr and int(r['stock_addr'],16)==addr and r['confidence'] in allowed), cdem.get(sym.name) or sym.name)
            res=vcmatch.compare_function(addr,sym,sec,ccoff,cdem,original,pe,imports_by_name)
            processed+=1
            if processed%500==0: print(f'compared {processed} object functions',flush=True)
            status=res['status']
            rank={'match':0,'match-data':1,'reloc-diff':2,'diff':3,'missing':4,'nocompile':5}
            if addr not in results or rank.get(status,9)<rank.get(results[addr]['status'],9):
                results[addr]={'status':status,'name':qual,'module':mod,'size':res.get('size'),'exe_size':res.get('exe_size'),'byte_matches':res.get('byte_matches',0),'byte_total':res.get('byte_total',res.get('exe_size',0)),'first_diff':res.get('first_diff',''),'diff_bytes':res.get('diff_bytes',''),'detail':'; '.join(res.get('relocs',[]) or res.get('notes',[]))}
# Preserve compiler-rejected functions in the target-space result table.
for mod,item in build.items():
    for qual,msg in item.get('dropped',{}).items():
        addr=func_by_qual.get(qual)
        if addr is not None and addr not in results:
            size=stock_sizes.get(addr,(None,0))[1]
            results[addr]={'status':'nocompile','name':qual,'module':mod,'size':0,'exe_size':size,'byte_matches':0,'byte_total':size,'detail':msg}
# Account for every stock function body, including unmapped target functions.
for addr,(name,size) in stock_sizes.items():
    results.setdefault(addr,{'status':'unmapped','name':name,'module':'','exe_size':size,'detail':'no conservative source-function mapping'})
counts=collections.Counter(r['status'] for r in results.values())
stock_bytes=sum(size for _,size in stock_sizes.values())
matched_bytes=sum(int(r.get('byte_matches') or 0) for r in results.values())
with (OUT/'results.tsv').open('w') as f:
    f.write('address\tstatus\tname\tmodule\tsize\texe_size\tbyte_matches\tbyte_total\tfirst_diff\tdiff_bytes\tdetail\n')
    for a,r in sorted(results.items()):
        detail=(r.get('detail') or '').replace('\t',' ').replace('\n',' ')
        f.write(f"{a:08x}\t{r['status']}\t{r.get('name','')}\t{r.get('module','')}\t{r.get('size','')}\t{r.get('exe_size','')}\t{r.get('byte_matches',0)}\t{r.get('byte_total',r.get('exe_size',0))}\t{r.get('first_diff','')}\t{r.get('diff_bytes','')}\t{detail}\n")
summary='\n'.join(f'{k}: {v}' for k,v in sorted(counts.items()))
summary+=f'\nexact function-body bytes (per-byte): {matched_bytes}/{stock_bytes} ({100*matched_bytes/stock_bytes:.2f}%)\n'
(OUT/'summary.txt').write_text(summary)
mode='exploratory one-to-one low-confidence map' if args.explore_low_confidence else 'conservative map'
print(f'stock compare from existing VC5 objects ({STOCK.name}); {mode}; no compile performed')
print(f'functions: {len(results)}; '+', '.join(f'{k}={v}' for k,v in sorted(counts.items())))
print(f'exact function-body bytes: {matched_bytes}/{stock_bytes} ({100*matched_bytes/stock_bytes:.2f}%)')
print(f'results: {OUT}/results.tsv')
