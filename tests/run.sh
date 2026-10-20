#!/bin/sh
# Usage: tests/run.sh ./imgconv   (dry runs: ImageMagick is not needed)
set -u
bin=${1:-./imgconv}
fail=0
tmp=$(mktemp)
check() {  # check <name> <job lines> <expected substring>
    printf "$2" > "$tmp"
    out=$("$bin" -n "$tmp" 2>&1)
    case $out in
        *"$3"*) echo "PASS $1" ;;
        *) echo "FAIL $1: expected '$3' in: $out"; fail=1 ;;
    esac
}
check basic    'a.png b.jpg 10x20\n'            "convert 'a.png' -resize 10x20 'b.jpg'"
check quality  'a.png out/b.webp 64x64 80\n'    "-quality 80 'out/b.webp'"
check comment  '# c\n\na.png b.png 1x1\n'       "convert 'a.png'"
check absolute '/etc/x.png b.jpg 1x1\n'         'paths must be relative'
check dotdot   'a/../../x.png b.jpg 1x1\n'      'paths must be relative'
check ext      'a.png b.gif 1x1\n'              'output must be'
check size     'a.png b.jpg 0x9\n'              'size must be'
check bigsize  'a.png b.jpg 5000x10\n'          'size must be'
check qual     'a.png b.jpg 9x9 101\n'          'quality must be'
check short    'a.png\n'                        'expected <input>'
rm -f "$tmp"
exit $fail
