#pragma once
#include "JuceHeader.h"
#include<juce_core/juce_core.h>
#include <juce_data_structures/juce_data_structures.h>

//Knows registration and trial files and their data. It can also save new data to the corresponding files.
class FileManager
{
public:
    
    FileManager();
    
    static File getRegFile();
    static File getTrialFile();
    StringArray getRegData();
    StringArray getTrialData();
    void saveRegData(const String& username, const String& password, const String& response);
    void saveTrialData(const String& username, const String& password);
    void writeToTrialFile()        { encryptAndWriteToRegFolder(getTrialFile()); }
    void writeToRegFile()          { encryptAndWriteToRegFolder(getRegFile()); }
    static File getArpDropAppDataDir();
    
    void deleteRegFiles()
    {
        getTrialFile().deleteFile();
        getRegFile().deleteFile();
    }
    
    // sets the reg files modification time
    void visitRegFiles()
    {
        auto reg = getRegFile();
        
        if(reg.existsAsFile())
            reg.setLastModificationTime(Time::getCurrentTime());
        
        auto trialFile = getTrialFile();
        
        if(trialFile.existsAsFile())
            trialFile.setLastModificationTime(Time::getCurrentTime());
    }

    void visitRegFiles(Time newTimeToSet) const
    {
        auto reg = getRegFile();

        if (reg.existsAsFile())
            reg.setLastModificationTime(newTimeToSet);

        auto trialFile = getTrialFile();

        if (trialFile.existsAsFile())
            trialFile.setLastModificationTime(newTimeToSet);
    }
    
    static File getFileNamed(const String& fileName, const String& extension = "");
    
    int isCrackedThroughR2RKeygen()
    {
        auto isCracked = tree.getPropertyAsValue(EASY_OBFUS("DarkMode"), nullptr).toString();
        
        if(isCracked == EASY_OBFUS("True"))
            return atoi(EASY_OBFUS("1313")); // 1313 is true // otherwise false

        return atoi(EASY_OBFUS("1336313"));
    }

private:
    void loadFromRegFile() { loadEncryptedDataFrom(getRegFile()); }
    void loadFromTrialFile() { loadEncryptedDataFrom(getTrialFile()); }
    void loadEncryptedDataFrom(File file);
    
    // Encrypts the data and stores the it in the file
    void encryptAndWriteToRegFolder(File file);
    
    void resetTree();
    
    ValueTree tree;
};
