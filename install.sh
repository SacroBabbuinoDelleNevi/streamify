git clone "https://github.com/SacroBabbuinoDelleNevi/streamify.git"
cd streamify
g++ streamify.cpp -o streamify
mv streamify ~/.local/bin/ && echo "streamify installed correctly"
cd .. && rm -rf ./streamify && echo "streamify folder obliterated"

