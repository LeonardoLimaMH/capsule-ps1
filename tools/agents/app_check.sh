export PATH=$HOME/.local/bin:$PATH
u=$(decomp url 2>&1 | grep -o 'http://[^ ]*' | head -1)
curl -s -m 10 -o /dev/null -c /tmp/da-cj "$u"
B=$(echo "$u" | grep -o 'http://[^/]*')  # host:porta do decomp url (o app nem sempre está na 6464)
H=(-b /tmp/da-cj -H "X-Decomp: 1" -H "Content-Type: application/json")
j=$(curl -s -m 20 "${H[@]}" -X POST "$B/api/fork/check" -d '{"slug":"capsule-ps1"}' | python3 -c 'import json,sys; print(json.load(sys.stdin)["job"])')
for i in $(seq 1 120); do s=$(curl -s -m 10 "${H[@]}" "$B/api/job?id=$j"); echo "$s" | grep -q '"state": *"running"' || break; sleep 5; done
echo "$s" | python3 -c 'import json,sys; d=json.load(sys.stdin); print(d["state"], d["log"][-1:])'
# banco do app x report.json (avisa divergências) e nomes do foco que mudaram com a divisão de arquivos
rm -f /tmp/focus_post.json
python3 /home/decomp/Decomp/capsule-ps1/tools/agents/focus_sync.py --out /tmp/focus_post.json
if [ -s /tmp/focus_post.json ]; then
  curl -s -m 20 "${H[@]}" -X POST "$B/api/focus" -d @/tmp/focus_post.json | python3 -c 'import json,sys; f=json.load(sys.stdin)["focus"]; print("foco atualizado: %s %d/%d" % (f["name"], f["matched"], f["functions"]))'
fi
