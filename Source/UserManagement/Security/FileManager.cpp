#include "FileManager.h"
#include <ea_common/Common/ErrorHandling.h>
#include "KeyGen.h"

FileManager::FileManager() : tree(EASY_OBFUS("EternalArpsRegistration"))
{
}

File FileManager::getFileNamed(const String& fileName, const String& extension)
{
    return getArpDropAppDataDir().getChildFile(fileName).withFileExtension(extension);
}

void FileManager::saveRegData(const String& username, const String& password, const String& response)
{
    tree.setProperty(EASY_OBFUS("Username"), username, nullptr);
    tree.setProperty(EASY_OBFUS("Serial"), password, nullptr);
    tree.setProperty(EASY_OBFUS("CHAP_Response"), response, nullptr);
}

void FileManager::saveTrialData(const String& username, const String& password)
{
    tree.setProperty(EASY_OBFUS("Username"), username, nullptr);
    tree.setProperty(EASY_OBFUS("Serial"), password, nullptr);
    tree.removeProperty(EASY_OBFUS("CHAP_Response"), nullptr);
}

File FileManager::getRegFile()
{
    return getFileNamed(EASY_OBFUS("Registration"), EASY_OBFUS("xml"));
}

File FileManager::getTrialFile()
{
    return getFileNamed(EASY_OBFUS("Trial"), EASY_OBFUS("xml"));
}

void FileManager::encryptAndWriteToRegFolder(File file)
{
    // If the file contains unecnrypted data, then keygen must have generated it
    String isCracked = juce::XmlDocument::parse(file) != nullptr ? EASY_OBFUS("YAAASE") : EASY_OBFUS("SGRWE");
    
    if (isCracked == EASY_OBFUS("YAAASE"))
    {
        tree.setProperty(EASY_OBFUS("DarkMode"), EASY_OBFUS("True"), nullptr); // means the plugin is cracked
    }

    if(auto xml = tree.createXml())
    {
        auto content = xml->toString();
        auto encryptedContent = Encryption::encrypt(EncryptionKeys::RegFileEncryptingDecrptingKey(), content);

        if(file.hasWriteAccess())
            file.replaceWithText(encryptedContent);
    }
}

void FileManager::loadEncryptedDataFrom(File file)
{
    resetTree();
    
    // Temporary if check = For old method of checking...
    if(auto xml = juce::XmlDocument::parse(file))
    {
        tree = ValueTree::fromXml(*xml);
        encryptAndWriteToRegFolder(file);
    }
    else if(file.loadFileAsString() != "")
    {
        auto decrpted = Encryption::decrypt(EncryptionKeys::RegFileEncryptingDecrptingKey(), file.loadFileAsString());
        
        if(auto xml2 = parseXML (decrpted))
            tree = ValueTree::fromXml(*xml2);
    }
}

void FileManager::resetTree()
{
    tree.setProperty(EASY_OBFUS("Username"), "", nullptr);
    tree.setProperty(EASY_OBFUS("Serial"), "", nullptr);
    tree.setProperty(EASY_OBFUS("CHAP_Response"), "", nullptr);
    tree.setProperty(EASY_OBFUS("DarkMode"), "", nullptr);
}

juce::StringArray FileManager::getTrialData()
{
    loadFromTrialFile();

    auto username = tree.getPropertyAsValue(EASY_OBFUS("Username"), nullptr).toString();
    auto password = tree.getPropertyAsValue(EASY_OBFUS("Serial"), nullptr).toString();

    return juce::StringArray(username, password);
}

StringArray FileManager::getRegData()
{
    loadFromRegFile();

    auto username = tree.getPropertyAsValue(EASY_OBFUS("Username"), nullptr).toString();
    auto password = tree.getPropertyAsValue(EASY_OBFUS("Serial"), nullptr).toString();
    auto response = tree.getPropertyAsValue(EASY_OBFUS("CHAP_Response"), nullptr).toString();
    
    return juce::StringArray(username, password, response);
}

File FileManager::getArpDropAppDataDir()
{
	auto dir = File::getSpecialLocation(File::commonApplicationDataDirectory);
	auto file = EASY_OBFUS("Pitch Innovations");

	if (EA::Platform::isMac())
		return dir.getChildFile(EASY_OBFUS("Application Support")).getChildFile(file).getChildFile(EASY_OBFUS("Eternal Arps"));

    auto appDir = dir.getChildFile(file).getChildFile(EASY_OBFUS("Eternal Arps"));

    if (!appDir.hasWriteAccess())
        appDir.setReadOnly(false, true);

	return appDir;
}
