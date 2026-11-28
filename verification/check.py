"""Compare the frozen target with the raw openings and newly produced game outcomes."""
from pathlib import Path
import hashlib
import json
import re
import sys

base = Path(__file__).resolve().parents[1]
receipts = base / "receipts"
logs = Path(sys.argv[1]) if len(sys.argv) > 1 else receipts / "local"
obj = json.loads((receipts / "submitted.json").read_text())
digest = obj.pop("payload_sha256")
payload = json.dumps(obj, sort_keys=True, separators=(",", ":")).encode()
if hashlib.sha256(payload).hexdigest() != digest:
    raise ValueError("submission checksum mismatch")
direct = (receipts / "mex-frontier.log").read_text()
for n in range(27, 38, 2):
    pair = []
    for side in ("outer", "inner"):
        matches = re.findall(rf"orbit family=gp n={n} {side}=(\d+) ", direct)
        if len(matches) != 1:
            raise ValueError(f"missing or duplicate opening at {n}")
        pair.append(int(matches[0]))
    mex = next(k for k in range(3) if k not in pair)
    local = (logs / f"gp-{n}.log").read_text()
    if re.findall(rf"^RESULT gp {n} (\d+)$", local, re.M) != [str(mex)]:
        raise ValueError(f"local root mismatch at {n}")
    if obj["values"][str(n)] != mex:
        raise ValueError(f"submission disagrees at {n}")
    for k in range(mex+1):
        for side, value in zip(("outer","inner"), pair):
            expected = int(value == k)
            rows = re.findall(rf"^GP {n} heap {k} {side}_child_loses ([01])$", local, re.M)
            if rows != [str(expected)]:
                raise ValueError(f"opening equality mismatch at {n}, {side}, {k}")
    print(n, *pair, mex)
