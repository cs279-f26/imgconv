# imgconv

Batch image conversion for the photo-upload pipeline. A job file lists one
conversion per line; `imgconv` validates every line and then runs
ImageMagick's `convert` for each, so the web front end never builds shell
commands itself.

```
# job file: <input> <output> <width>x<height> [quality]
uploads/cat.png    thumbs/cat.jpg    128x128   85
uploads/dog.jpeg   thumbs/dog.jpg    256x256
```

```
$ ./imgconv -n jobs.txt          # dry run: print the commands
convert 'uploads/cat.png' -resize 128x128 -quality 85 'thumbs/cat.jpg'
...
$ ./imgconv jobs.txt
OK 2 converted, 0 failed
```

Rules enforced on every line:

- input and output are relative paths (no leading `/`, no `..` segment);
- the output extension is `.jpg`, `.png`, or `.webp`;
- width and height are between 1 and 4096; quality, if given, 1 to 100;
- blank lines and lines starting with `#` are skipped.

## Building

`make` builds `./imgconv`; `make test` runs the tests (dry runs only, so
ImageMagick is not needed for them). `make fuzz CC=clang` builds a libFuzzer
harness for the job-file parser.
