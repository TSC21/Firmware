# cmake -DIN=file -DOUT=file.inc -P embed.cmake: the bytes of a file as text for an array
file(READ ${IN} hex HEX)
string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," bytes "${hex}")
file(WRITE ${OUT} "${bytes}\n")
