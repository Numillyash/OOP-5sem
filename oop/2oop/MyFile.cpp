

MyFile::MyFile(char* fname)
{
	if (!(fd = fopen(fname_client, "ab")))
	{
		printf("Error open file\n");
		return;
	}
}
MyFile::~MyFile()
{
	fclose(fd);
}
int MyFile::read(char* buf,size_t size_buf)
{
	return fread(buf, sizeof(char), size_buf, fd)
}
void MyFile::write(char* str,size_t size)
{
	fwrite(str, 1, size, fd);
}

unsigned long MyFile::size()
{
	fseek(fd, 0, SEEK_END);
	unsigned long size = ftell(fd);
	fseek(fd, 0, SEEK_SET);
	return size;
}

