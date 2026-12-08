mkdir -p build
FILE="$1"
echo "
#include \"../content/contest/template.cpp\"
#include \"../$FILE\"
" >build/temp.cpp
"${CXX:-g++}" -Wall -Wextra -Wfatal-errors -Wconversion -std=gnu++17 -fsyntax-only build/temp.cpp && rm build/temp.cpp
