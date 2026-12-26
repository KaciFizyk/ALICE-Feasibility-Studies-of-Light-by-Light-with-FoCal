lhe_to_root: lhe_to_root.cpp
	g++ -o lhe_to_root lhe_to_root.cpp `root-config --cflags --libs`

	
INPUTS_DIR = ../Inputs
OUTPUT_FILE = output_file

lhe_to_root_binary: lhe_to_root.cpp
	g++ -o lhe_to_root_binary lhe_to_root.cpp `root-config --cflags --libs`

lhe_to_root: lhe_to_root_binary
	echo '#!/bin/bash' > lhe_to_root
	echo 'if [ "$#" -ne 2 ]; then' >> lhe_to_root
	echo '  echo "Usage: ./lhe_to_root input_file output_file"' >> lhe_to_root
	echo '  exit 1' >> lhe_to_root
	echo 'fi' >> lhe_to_root
	echo 'mkdir -p $(INPUTS_DIR)' >> lhe_to_root
	echo 'OUTPUT_FILE=$(INPUTS_DIR)/$$(basename $$2)' >> lhe_to_root
	echo './lhe_to_root_binary "$$1" "$$OUTPUT_FILE"' >> lhe_to_root
	chmod +x lhe_to_root
	
hepmc_to_root: hepmc_to_root.py
	echo '#!/bin/bash' > hepmc_to_root
	echo 'if [ "$#" -ne 2 ]; then' >> hepmc_to_root
	echo '  echo "Usage: ./hepmc_to_root input_file output_file"' >> hepmc_to_root
	echo '  exit 1' >> hepmc_to_root
	echo 'fi' >> hepmc_to_root
	echo 'mkdir -p $(INPUTS_DIR)' >> hepmc_to_root
	echo 'OUTPUT_FILE=$(INPUTS_DIR)/$$(basename $$2)' >> hepmc_to_root
	echo 'python3 $$(dirname $$0)/hepmc_to_root.py "$$1" "$$OUTPUT_FILE"' >> hepmc_to_root
	chmod +x hepmc_to_root
