#!/bin/bash
echo ""
echo ""
echo "encode:"
opt -load /opt/llvm-2.6-debug/lib/libCS6241Project0.so -project0_callgraph  -project0_loop -project0  ./g721/g721encode/Output/encode.llvm.bc > tmp.bc
echo ""
echo ""
echo "cjpeg:"
opt -load /opt/llvm-2.6-debug/lib/libCS6241Project0.so -project0_callgraph  -project0_loop -project0 ./jpeg/jpeg-6a/Output/cjpeg.llvm.bc > tmp.bc
echo ""
echo ""
echo "mpeg2decode:"
opt -load /opt/llvm-2.6-debug/lib/libCS6241Project0.so -project0_callgraph  -project0_loop -project0 ./mpeg2/mpeg2dec/Output/mpeg2decode.llvm.bc > tmp.bc
echo ""
echo ""
echo "toast:"
opt -load /opt/llvm-2.6-debug/lib/libCS6241Project0.so -project0_callgraph  -project0_loop -project0 ./gsm/toast/Output/toast.llvm.bc > tmp.bc
echo ""
echo ""
echo "rawdaudio:"
opt -load /opt/llvm-2.6-debug/lib/libCS6241Project0.so -project0_callgraph  -project0_loop -project0 ./adpcm/rawdaudio/Output/rawdaudio.llvm.bc > tmp.bc
echo ""
echo ""
echo "rawcaudio:"
opt -load /opt/llvm-2.6-debug/lib/libCS6241Project0.so -project0_callgraph  -project0_loop -project0 ./adpcm/rawcaudio/Output/rawcaudio.llvm.bc > tmp.bc


