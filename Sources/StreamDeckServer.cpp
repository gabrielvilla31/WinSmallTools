#include <iostream>
#include <string>
#include <vector>
#include "tinyxml.h"
#include <windows.h>
#include <thread>
#include "StreamDeckServer.h"

// Declare actionBoutton struct type
struct actionBoutton {
	std::string id;
	std::string actionToPerfomPress;
	std::string argPress;
	std::string actionToPerfomHold;
	std::string argHold;
};


bool isXmlFileValid(const std::string& filePath)
{
	TiXmlDocument xmlDoc;
	if (!xmlDoc.LoadFile(filePath.c_str()))
	{
		std::cout << "Failed to parse XML file: " << filePath << std::endl;
		std::cout << "Error description: " << xmlDoc.ErrorDesc() << std::endl;
		return false;
	}

	return true;
}


void ReadConfig(const std::string& path, std::vector<actionBoutton>& buttonsAction) {
	if (isXmlFileValid(path.c_str()))
	{
		TiXmlDocument xmlDoc(path.c_str());
		if (xmlDoc.LoadFile())
		{
			// XML file loaded successfully
			TiXmlElement* rootElement = xmlDoc.RootElement();
			if (rootElement)
			{
				//Read XML files and add actions
				TiXmlElement* child = rootElement->FirstChildElement("node");
				while (child) {
					const char* id = child->Attribute("id");
					const char* actionPress = child->Attribute("actionPress");
					const char* argPress = child->Attribute("argPress");
					const char* actionHold = child->Attribute("actionHold");
					const char* argHold = child->Attribute("argHold");

					if (id && actionPress && argPress && actionHold && argHold)
					{
						struct actionBoutton temp;
						temp.id = id;
						temp.actionToPerfomPress = actionPress;
						temp.argPress = argPress;
						temp.actionToPerfomHold = actionHold;
						temp.argHold = argHold;
						buttonsAction.push_back(temp);
					}
					else
					{
						std::cerr << "Invalid node entry in config; skipping.\n";
					}
					child = child->NextSiblingElement();
				}
			}
		}
		else
		{
			std::cerr << "Syntax error on config file \n";

		}

	}
	else
	{
		std::cerr << "Error reading on Config file \n";

	}
}

//arg press : 1 for press, 0 for hold
std::string GetAction(const std::string& id, const std::vector<actionBoutton>& buttonsAction, bool press) {

	for (int i = 0; i < buttonsAction.size(); i++)
	{
		if (id == buttonsAction[i].id)
		{
			if (press) {
				return buttonsAction[i].actionToPerfomPress;
			}
			else return buttonsAction[i].actionToPerfomHold;
		}
	}
	return "None";
}


std::string GetArg(const std::string& id, const std::vector<actionBoutton>& buttonsAction, bool press) {

	for (int i = 0; i < buttonsAction.size(); i++)
	{
		if (id == buttonsAction[i].id)
		{
			if (press) {
				return buttonsAction[i].argPress;
			}
			else return buttonsAction[i].argHold;

		}
	}
	return "None";
}


void StartScript(const std::string path)
{
	if (path.empty())
	{
		std::cerr << "Empty script path.\n";
		return;
	}

	// Extract script directory path
	std::string::size_type pos = path.find_last_of("\\/");
	std::string scriptDir;
	if (pos != std::string::npos)
	{
		scriptDir = path.substr(0, pos);
	}

	// Save current path
	char originalDir[MAX_PATH];
	DWORD currentDirLength = GetCurrentDirectoryA(MAX_PATH, originalDir);
	bool canRestoreDirectory = currentDirLength > 0 && currentDirLength < MAX_PATH;

	// Set current directory to script directory
	if (!scriptDir.empty())
	{
		SetCurrentDirectoryA(scriptDir.c_str());
	}


	STARTUPINFOA si = { sizeof(si) };
	PROCESS_INFORMATION pi;
	std::string commandstd = "cmd.exe /c \"\"" + path + "\"\"";
	// Full command to run the batch file
	std::vector<char> commandBuffer(commandstd.begin(), commandstd.end());
	commandBuffer.push_back('\0');


	// Create the process
	if (CreateProcessA(
		NULL,                // No module name (use command line)
		commandBuffer.data(),      // Command line
		NULL,                // Process handle not inheritable
		NULL,                // Thread handle not inheritable
		FALSE,               // Set handle inheritance to FALSE
		CREATE_NEW_CONSOLE,            // 0 for no console
		NULL,                // Use parent's environment block
		NULL,                // Use parent's starting directory 
		&si,                 // Pointer to STARTUPINFO structure
		&pi)                 // Pointer to PROCESS_INFORMATION structure
		)
	{
		// Wait until child process exits
		WaitForSingleObject(pi.hProcess, INFINITE);

		// Get exit code
		DWORD exitCode;
		GetExitCodeProcess(pi.hProcess, &exitCode);
		std::cout << "Batch file exited with code: " << exitCode << std::endl;

		// Close process and thread handles
		CloseHandle(pi.hProcess);
		CloseHandle(pi.hThread);

	}
	else {
		std::cerr << "CreateProcess failed (" << GetLastError() << ").\n";
	}

	if (canRestoreDirectory)
	{
		SetCurrentDirectoryA(originalDir);
	}
}


void LockPcAndMute() {
	keybd_event(VK_MEDIA_STOP, 0, 0, 0);
	keybd_event(VK_MEDIA_STOP, 0, KEYEVENTF_KEYUP, 0);
	LockWorkStation();
}

void ShutdownPC() {
	system("shutdown /s /t 0");
}

void ExecuteAction(const std::string& id, const std::vector<actionBoutton>& buttonsAction)
{
	//Read Acion and do it
	size_t delimiterPos = id.find('/');
	if (delimiterPos != std::string::npos) {
		std::string firstPart = id.substr(0, delimiterPos);
		std::string secondPart = id.substr(delimiterPos + 1);
		bool press = false;
		if (secondPart == "Press") press = true;

		std::string actionToPerform = GetAction(firstPart, buttonsAction, press);

		if (actionToPerform == "script")
		{
			StartScript(GetArg(firstPart, buttonsAction, press));
		}
		if (actionToPerform == "lock")
		{
			LockPcAndMute();
		}
		if (actionToPerform == "shutdown")
		{
			ShutdownPC();
		}
	}

}


void Loop(const std::vector<actionBoutton>& buttonsAction)
{
	HANDLE hSerial;
	DCB dcbSerialParams = { 0 };
	COMMTIMEOUTS timeouts = { 0 };
	std::vector<std::string> ports;
	for (int i = 0; i < 10; i++) {
		ports.push_back("\\\\.\\COM"+ std::to_string(i));
	}

	while (true) {

		for (int i = 0; i < ports.size(); i++) {
			//open serial port
			hSerial = CreateFileA(ports[i].c_str(), GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL);
			if (hSerial == INVALID_HANDLE_VALUE) {
				std::cerr << "Error connectting to " << ports[i].c_str() << "\n";
				continue;
			}

			dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
			if (!GetCommState(hSerial, &dcbSerialParams)) {
				std::cerr << "Error GetCommState\n";
				CloseHandle(hSerial);
				continue;
			}

			dcbSerialParams.BaudRate = CBR_9600;
			dcbSerialParams.ByteSize = 8;
			dcbSerialParams.StopBits = ONESTOPBIT;
			dcbSerialParams.Parity = NOPARITY;

			if (!SetCommState(hSerial, &dcbSerialParams)) {
				std::cerr << "Error SetCommState\n";
				CloseHandle(hSerial);
				continue;
			}

			// Timeout
			timeouts.ReadIntervalTimeout = 50;
			timeouts.ReadTotalTimeoutConstant = 50;
			timeouts.ReadTotalTimeoutMultiplier = 10;
			SetCommTimeouts(hSerial, &timeouts);


			char buffer[128];
			DWORD bytesRead;
			bool noError = true;
			std::cout << "Connected to " << ports[i].c_str() << ". \n";
			// Loop reading serial
			while (noError) {

				if (ReadFile(hSerial, buffer, sizeof(buffer) - 1, &bytesRead, NULL)) {
					if (bytesRead > 0) {
						buffer[bytesRead] = '\0';  // Fin de chaîne
						std::cout << "Received: " << buffer << ". ";
						std::string id(buffer);
						std::thread worker(ExecuteAction, id, buttonsAction);  // Launch thread
						worker.detach();
					}
				}
				else {
					std::cerr << "Error ReadFile (message received over serial \n";
					noError = false;
				}
				Sleep(100);
			}
			CloseHandle(hSerial);
		}
		Sleep(2000);
	}
	CloseHandle(hSerial);
}


void StreamDeckServer::run(const std::string& configFilePath)
{
	std::vector<actionBoutton> buttonsAction;

	ReadConfig(configFilePath, buttonsAction);
	Loop(buttonsAction);
}