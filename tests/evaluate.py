import csv, subprocess, sys
en_exe, es_exe, path = sys.argv[1:]
for lang, binary in (("en", en_exe), ("es", es_exe)):
    profile = subprocess.check_output([binary, "--profile"], encoding="utf-8").strip().split("\t")
    if len(profile) != 2 or profile[0] != lang:
        raise SystemExit(f"Perfil incorrecto para {lang}: {profile!r}")
with open(path, encoding="utf-8", newline="") as f:
    rows = list(csv.DictReader(f, delimiter="\t"))
totals = {lang: [0,0,0,0,0,0] for lang in ("en","es")}
bad = []
predictions = {}
for row in rows:
    binary = {"en": en_exe, "es": es_exe}[row["lang"]]
    out = subprocess.check_output([binary,"--eval",row["source"],row["question"]], encoding="utf-8").rstrip("\r\n").split("\t")
    intent, rel, unresolved = out
    gold = set(filter(None,row["relations"].split(";")))
    pred = set(filter(None,rel.split(";")))
    predictions[row["id"]] = (intent, pred, int(unresolved))
    t = totals[row["lang"]]
    t[0]+=1; t[1]+=intent==row["intent"]; t[2]+=len(gold & pred); t[3]+=len(pred-gold); t[4]+=len(gold-pred)
    t[5]+=int(unresolved)==int(row["unresolved"])
    if intent!=row["intent"] or pred!=gold or int(unresolved)!=int(row["unresolved"]):
        bad.append((row["id"],out,row["intent"],row["relations"],row["unresolved"]))
for lang,(n,correct,tp,fp,fn,un) in totals.items():
    precision=tp/(tp+fp) if tp+fp else 0
    recall=tp/(tp+fn) if tp+fn else 0
    f1=2*precision*recall/(precision+recall) if precision+recall else 0
    print(f"{lang}: intent={correct}/{n} P={precision:.3f} R={recall:.3f} F1={f1:.3f} unresolved={un}/{n}")
from pathlib import Path
with open(Path(path).with_name("pairs.tsv"), encoding="utf-8", newline="") as f:
    pairs = list(csv.DictReader(f, delimiter="\t"))
for pair in pairs:
    if predictions[pair["en"]] != predictions[pair["es"]]:
        bad.append(("pair", pair))
print(f"EN–ES paired agreement={sum(predictions[p['en']] == predictions[p['es']] for p in pairs)}/{len(pairs)}")
if bad:
    for x in bad: print("FAIL",x)
    sys.exit(1)
print("LSS-H10 contraste piloto PASS")
