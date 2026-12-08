# Ignores whitespace, comments and GCC target pragmas.
code=$(sed '/#pragma GCC target/d' |
       "${KACTL_CPP:-cpp}" -dD -P -fpreprocessed -undef) || exit 1
printf '%s' "$code" | tr -d '[:space:]' | md5sum | cut -c-6
