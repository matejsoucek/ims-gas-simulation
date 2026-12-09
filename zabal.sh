#!/bin/bash
# Vytvori archiv k odevzdani: 09_<login>.zip
# Pouziti: ./zabal.sh xlogin00

LOGIN=${1:-xsoucem00}
ARCHIV="09_$LOGIN.zip"

# do archivu patri jen tyto soubory a slozky
SOUBORY="src experiments results Makefile README.md studie.pdf"

for f in $SOUBORY; do
    if [ ! -e "$f" ]; then
        echo "Chybi $f, archiv nevytvoren."
        exit 1
    fi
done

rm -f "$ARCHIV"
zip -r "$ARCHIV" $SOUBORY -x "*.o" "*__pycache__*"

echo
echo "Hotovo: $ARCHIV"
unzip -l "$ARCHIV" | tail -n 1
