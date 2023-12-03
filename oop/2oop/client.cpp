#define _CRT_SECURE_NO_WARNINGS
#include "../interface/interface_h.h"
#include <stdlib.h>
#include <stdio.h>

#define SIZE_BLOCK (1024*128)
void* __RPC_USER midl_user_allocate(size_t cBytes)
{
	return malloc(cBytes);
}
void __RPC_USER midl_user_free(void __RPC_FAR* p)
{
	free(p);
}


RPCclient::RPCclient(RPC_WSTR *ip,RPC_WSTR *port,RPC_WSTR* uuid)
{
	//добавить копирование ip в this->ip аналогично порта и uuid
	//не printf а бросать исключения

	RPC_STATUS status;
	RPC_WSTR* szStringBinding;
	status = RpcStringBindingCompose(uuid, (RPC_WSTR)L"ncacn_ip_tcp", ip, port, NULL, &szStringBinding);
	if (status)
	{
		printf("Connection error\n");
	}
	status = RpcBindingFromStringBinding(szStringBinding,
		&IDL_handle);
	if (status)
	{
		printf("RPC error\n");
	}
}


bool RPCclient::login(WCHAR login,WCHAR pas)
{
	unsigned int lsize = sizeof(login);
	unsigned int psize = sizeof(pas);
	if (-1 == RPCLogIn(IDL_handle, login, pas, lsize, psize))
	{
		printf("RPCLogIn error\n");
		return -1;
	}
	else return 0;
}
bool RPCclient::DownloadFileInServer(char* fname)
{
	MyFile file(fname);
	unsigned int size_fname = strlen(fname_server) + 1;
	unsigned long size_fdata = RPCGetSizeFile(IDL_handle, fname_server, size_fname);
	if (size_fdata == 0)
	{
		printf("Error RPCGetSizeFile\n");
		return;
	}
	char fdata[SIZE_BLOCK];
	unsigned int block_cnt = (size_fdata / (SIZE_BLOCK)) + 1;
	for (int i = 0; i < block_cnt;++i, block_cnt)
	{
		int res = RPCDownloadFile(IDL_handle, (unsigned char*)fname_server, fdata, size_fname, i);
		if (res == -1)
		{
			printf("Error RPCDownloadFile\n");
			return;
		}
		file.write(fdata,res)
	}
	printf("Ok RPCDownloadFile\n");

}
bool RPCclient::UploadFileToServer(char* fname_client,char* fname_server)
{
	MyFile file(fname_client);
	unsigned int size_fname = strlen(fname_server) + 1;
	char fdata[SIZE_BLOCK];
	int error_cnt = 0;
	int res = file.read(fdata,SIZE_BLOCK);
	int error = RPCUploadFile(IDL_handle, fname_server, fdata, size_fname, res, "wb", sizeof("wb"));
	if (error == -1)
	{
		printf("Error RPCUploadFile\n");
		return;
	}

	res = file.read(fdata, SIZE_BLOCK);
	while (res)
	{
		RPCUploadFile(IDL_handle, fname_server, fdata, size_fname, res,"ab+",sizeof("a+b"));
		if (error == -1)
		{
			printf("Error RPCUploadFile\n");
			break;
		}
		res = file.read(fdata, SIZE_BLOCK);
	}
}
bool RPCclient::DeleteFileOnServer(char* fname)
{
	unsigned int size_fname = strlen(fname_server) + 1;
	int res = RPCDeleteFile(IDL_handle, fname_server, size_fname);
	if (res == -1)
		printf("Error RPCDeleteFile\n");
	else
		printf("Ok RPCDeleteFile\n");
}



