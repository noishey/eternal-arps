#!/bin/bash

if [ -d /Applications/Pitch\ Innovations/Eternal\ Arps ]; then
	sudo rm -rf "/Applications/Pitch Innovations/Eternal Arps"
fi

if [ -d /Users/Shared/Pitch\ Innovations/Eternal\ Arps ]; then
	sudo rm -rf "/Users/Shared/Pitch Innovations/Eternal Arps"
fi

if [ -d /Library/Application\ Support/Pitch\ Innovations ]; then
	sudo rm -rf "/Library/Application Support/Pitch Innovations"
fi

if [  /Library/Audio/Plug-Ins/Components/Eternal\ Arps.component ]; then
	sudo rm -rf "/Library/Audio/Plug-Ins/Components/Eternal Arps.component"
fi

if [  /Library/Audio/Plug-Ins/VST/Eternal\ Arps.vst ]; then
	sudo rm -rf "/Library/Audio/Plug-Ins/VST/Eternal Arps.vst"
fi

if [  /Library/Audio/Plug-Ins/VST3/Eternal\ Arps.vst3 ]; then
	sudo rm -rf "/Library/Audio/Plug-Ins/VST3/Eternal Arps.vst3"
fi

if [  /Library/Audio/Plug-Ins/Components/Eternal\ Arps\ MFX.component ]; then
	sudo rm -rf "/Library/Audio/Plug-Ins/Components/Eternal Arps MFX.component"
fi

if [  /Library/Audio/Plug-Ins/VST/Eternal\ Arps\ MFX.vst ]; then
	sudo rm -rf "/Library/Audio/Plug-Ins/VST/Eternal Arps MFX.vst"
fi