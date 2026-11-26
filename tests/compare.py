"""Compare the interpreter with the reference on the public traces."""
import argparse
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument('--executable', default='./build/code')
parser.add_argument('--data', default='/workspace/data/007')
args = parser.parse_args()
failed = 0
traces = sorted(Path(args.data).glob('trace*.txt'))
for trace in traces:
    data = trace.read_bytes()
    expected = subprocess.run(['./Basic-Demo-64bit'], input=data,
                              capture_output=True, timeout=5, check=True)
    actual = subprocess.run([args.executable], input=data,
                            capture_output=True, timeout=5)
    if actual.returncode or actual.stdout != expected.stdout:
        failed += 1
        print(trace.name, 'FAILED')
        print('Expected:', repr(expected.stdout))
        print('Actual:  ', repr(actual.stdout))
        print(actual.stderr.decode(errors='replace'))
print(f'{len(traces) - failed}/{len(traces)} traces passed')
raise SystemExit(bool(failed))
