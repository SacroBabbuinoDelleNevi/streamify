git clone "https://github.com/SacroBabbuinoDelleNevi/streamify.git"
cd streamify
if  ! g++ --version >/dev/null 2>&1;  then
	echo "You have to install g++. Want me to do it? Y/n"
	read install_gpp
	if [ "$install_gpp" = "Y" ]; then
		sudo apt install g++
	else
		exit 1
	fi
fi
g++ streamify.cpp -o streamify
echo "Want me to install it system-wide? Y/n"
read system
if [ "$system" = "Y" ]; then
	if sudo mv streamify /usr/local/bin/ ; then
		echo "streamify installed correctly"
	else
		echo "could not move streamify to /usr/local/bin"
		exit 1
	fi
else
	if mv streamify ~/.local/bin/ ; then
		echo "streamify installed correctly"
	else
		echo "could not move streamify to ~/.local/bin/"
		exit 1
	fi
fi
echo "Wanna keep source? Y/n"
read source
if [ "$source" != "Y" ]; then
	cd .. && rm -rf ./streamify && echo "streamify folder obliterated"
fi
