#!/bin/sh
# Crea el acceso directo de Pet-Clinic-App en el menú y en el escritorio (Lubuntu).
set -eu
raiz=$(cd "$(dirname "$0")/.." && pwd)
menu="$HOME/.local/share/applications"
escritorio=$(xdg-user-dir DESKTOP 2>/dev/null || echo "$HOME/Desktop")
mkdir -p "$menu"

acceso="$menu/petclinic.desktop"
cat > "$acceso" <<FIN
[Desktop Entry]
Type=Application
Name=Pet-Clinic-App
Comment=Gestion de una veterinaria
Exec=qterminal -w "$raiz/PetClinicApp" -e "$raiz/build/petclinic"
Icon=$raiz/assets/petclinic.svg
Terminal=false
Categories=Office;
FIN
chmod +x "$acceso"
echo "Creado: $acceso"

if [ -d "$escritorio" ]; then
    cp "$acceso" "$escritorio/petclinic.desktop"
    chmod +x "$escritorio/petclinic.desktop"
    echo "Creado: $escritorio/petclinic.desktop"
fi
