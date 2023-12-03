
void* __RPC_USER midl_user_allocate(size_t cBytes)
{
	return malloc(cBytes);
}
void __RPC_USER midl_user_free(void __RPC_FAR* p)
{
	free(p);
}

RPCserver::RPCserver(RPC_WSTR *port)
{
	RPC_STATUS status;
	status = RpcServerRegisterIfEx(
		InterfaceRPC_v1_0_s_ifspec,
		NULL,
		NULL,
		RPC_IF_ALLOW_CALLBACKS_WITH_NO_AUTH,
		RPC_C_LISTEN_MAX_CALLS_DEFAULT,
		SecurityCallback);
	if (status)
	{
		printf("myerror1\n");
		return 0;
	}
	status = RpcServerUseProtseqEp(
		(RPC_WSTR)L"ncacn_ip_tcp",
		RPC_C_PROTSEQ_MAX_REQS_DEFAULT, // çàâèñèò îò âûáðàííîé ïîñëåäîâàòåëüíîñòè ïðîòîêîëà
		(RPC_WSTR)port,
		NULL);
	if (status)
	{
		printf("myerror2\n");
		return 0;
	}
	
	RPC_BINDING_VECTOR* rpcBindingVector;
	status = RpcServerInqBindings(&rpcBindingVector);
	if (status)
	{
		printf("myerror3\n");
		return 0;
	}
	status = RpcEpRegister(InterfaceRPC_v1_0_s_ifspec, rpcBindingVector, NULL, NULL);

	if (status)
	{
		printf("myerror4\n");
		return 0;
	}
	RpcServerRegisterAuthInfo(
		NULL,             // èìÿ ïðèíöèïàëà
		RPC_C_AUTHN_WINNT,     // ñåðâèñ àóòåíòèôèêàöèè
		NULL,NULL);
	status = RpcServerListen(
		1,
		RPC_C_LISTEN_MAX_CALLS_DEFAULT,
		FALSE);
	if (status)
	{
		printf("myerror5\n");
		return 0;
	}
}
RPCserver::int RPCLogin(handle_t IDL_handle, char* login, char* password,
	unsigned int size_log, unsigned long size_pas)
{
	handle_t token;
	return clients.AddClient(IDL_handle,login,password);
}
RPCserver::unsigned long RPCGetsizeFile(handle_t IDL_handle,
	char* fname, unsigned int size_fname)
{
	handle_t token = GetClientToken(IDL_handle);
	if (ImpersonateLoggedOnUser(token) == 0)
	{
		printf("ImpersonateLoggedOnUser error\n");
		return 0;
	}
	MyFile file(fname);
	return file.size();
}
RPCserver::int RPCDownloadFile(handle_t IDL_handle, char *fname,char *fdata,
	unsigned int size_fname, unsigned long cnt_block)
{
	handle_t token = GetClientToken(IDL_handle);
	if (ImpersonateLoggedOnUser(token) == 0)
	{
		printf("ImpersonateLoggedOnUser error\n");
		return -1;
	}
	MyFile file(fname);
	return file.read(fdata,1024 * 128)
}
RPCserver::int RPCUploadFile(handle_t IDL_handle, char* fname, char* fdata,
	unsigned int size_fname, unsigned int size_fdata,char* mode,
	unsigned int size_mode)
{
	if (size_fdata > 1024*128)return -1;
	printf("RPCUploadFile\n");
	handle_t token = GetClientToken(IDL_handle);
	if (ImpersonateLoggedOnUser(token) == 0)
	{
		printf("ImpersonateLoggedOnUser error\n");
		return -1;
	}
	FILE* fd = fopen((char*)fname, mode);
	if (!fd) return -1;
	fwrite(fdata, 1, size_fdata, fd);
	fclose(fd);
	return 0;
}
RPCserver::int RPCDeleteFile(handle_t IDL_handle, char* fname, unsigned int size_fname)
{
	handle_t token = GetClientToken(IDL_handle);
	if (ImpersonateLoggedOnUser(token) == 0)
	{
		printf("ImpersonateLoggedOnUser error\n");
		return -1;
	}
	return remove(fname);
}