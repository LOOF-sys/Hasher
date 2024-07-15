#include "hasher.hpp"


char shit[] = R"()";

int main()
{
	OFSTRUCT BasicFileInfo = {};
	auto File = (HANDLE)OpenFile("HashMe.txt", &BasicFileInfo, OF_READ);
	if (File == INVALID_HANDLE_VALUE || !File)
	{
		printf("Could not open file\n");
		system("pause");
		return 0;
	}

	LARGE_INTEGER FullFileSize = {};
	if (!GetFileSizeEx(File, &FullFileSize))
	{
		printf("Failed to get file size\n");
		system("pause");
		return 0;
	}
	uint64_t FileSize = FullFileSize.QuadPart;

	auto FileData = (PBYTE)VirtualAlloc(nullptr, FileSize, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (!FileData)
	{
		printf("Could not allocate file data\n");
		system("pause");
		return 0;
	}

	if (!ReadFile(File, FileData, FileSize, NULL, NULL))
	{
		printf("Failed to readfile\n");
		system("pause");
		return 0;
	}

	const char* stringshit = shit;
	uint64_t number = 0xFFFFFFFFEEEEEEEE;
	std::cout << Hasher_CreateHashOf((uint64_t*)FileData, FileSize, false, 0, 0) << std::endl;
	system("pause");
}