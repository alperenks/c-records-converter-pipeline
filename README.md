# Records Pipeline in C

This program converts student records from a CSV file to a binary `.dat` file, then exports an XML file.

## Features
- Reads `records.csv` → outputs `output_records.dat`
- Reads `.dat` → generates XML with sorted student IDs
- Basic endian handling
- JSON and XSD parsing code is included but commented out

## Project Structure
```
src/records_pipeline.c         # main C source
data/records.csv               # input CSV
data/setupParams.json          # optional config (unused)
sample_outputs/output_records.dat
sample_outputs/...xml
docs/Documentation.docx
.gitignore
Makefile
README.md
```

## Build
```bash
make
./records_pipeline
```

or directly:

```bash
gcc -O2 -std=c11 -Wall -o records_pipeline src/records_pipeline.c
./records_pipeline
```

## Run
Program expects `records.csv` in current dir. From repo root:
```bash
cp data/records.csv .
./records_pipeline
```

Outputs: `output_records.dat` and XML file.

## Roadmap
- Add CLI arguments for input/output paths
- Move generated files into a build directory
- Enable JSON config parsing and XML schema validation

## License
MIT