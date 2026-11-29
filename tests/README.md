# Testy

Každý test je textový soubor s příkazy (např. pohyb.txt)
a k němu soubor s očekávaným výstupem (pohyb.ocekavane).

Test spustí hru s příkazy a porovná výstup:
./hra < tests/pohyb.txt | diff - tests/pohyb.ocekavane

Když se výstup liší, test neprošel. Všechny testy pustí: make test
