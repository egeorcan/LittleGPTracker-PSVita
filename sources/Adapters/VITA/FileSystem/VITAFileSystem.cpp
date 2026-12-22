
#include "VITAFileSystem.h"
#include "System/Console/Trace.h"
#include <string.h>
#include <stdarg.h>
#include <string>
#include <Application/Utils/wildcard.h>

#include <ctype.h>
#include <stdio.h>
#include <sys/stat.h>

VITAFile::VITAFile(SceUID file) {
	file_=file ;
	writeBufferPos_=0 ;
}

VITAFile::~VITAFile() {
}

int VITAFile::Read(void *ptr,int size, int nmemb) {
	// Same contract as fread: number of complete items, 0 on error
	flush() ;
	if (size<=0||nmemb<=0) return 0 ;
	int bytes=sceIoRead(file_,ptr,size*nmemb);
	return (bytes>0)?bytes/size:0 ;
}

void VITAFile::flush() {
	if (writeBufferPos_>0) {
		sceIoWrite(file_,writeBuffer_,writeBufferPos_);
	}
	writeBufferPos_=0 ;
}

int VITAFile::Write(const void *ptr,int size, int nmemb) {
	int len=size*nmemb ;
	if (writeBufferPos_+len>WRITE_BUFFER_SIZE) {
		flush() ;
	}
	if (len>WRITE_BUFFER_SIZE) {
		sceIoWrite(file_,ptr,len);
	} else {
		memcpy(writeBuffer_+writeBufferPos_,ptr,len) ;
		writeBufferPos_+=len ;
	}
	return  len ;
}

void VITAFile::Printf(const char *fmt, ...) {
	char buffer[1024] ;
    va_list args;
    va_start(args,fmt);

    vsnprintf(buffer,sizeof(buffer),fmt,args );
	Write(buffer,strlen(buffer),1) ;	
    va_end(args);
}

void VITAFile::Seek(long offset,int whence) {
	// Pending bytes belong to the current position, write them before moving
	flush() ;
	sceIoLseek(file_,offset,whence);
}

long VITAFile::Tell() {
	flush() ;
	return (long)sceIoLseek(file_,0,SCE_SEEK_CUR);
}

void VITAFile::Close() {
	flush() ;
	sceIoClose(file_) ;
}
//

VITADir::VITADir(const char *path):I_Dir(path) {
}

void VITADir::GetContent(char *mask) {

	Empty() ;

	SceIoDirent de;
	memset(&de,0,sizeof(SceIoDirent));

	SceUID fd=sceIoDopen(path_);
	if(fd<0) {
		Trace::Error("Failed to open %s",path_);
		return;
	}

	if (!(strcmp(path_, "ux0:/data/lgpt") == 0 || strcmp(path_, "ux0:/data/lgpt/") == 0)) {
		std::string fullpath=path_ ;
		if (path_[strlen(path_)-1]!='/') {
			fullpath+="/" ;
		}
		fullpath+=".." ;
		
		Path *path=new Path(fullpath.c_str()) ;
		Insert(path) ;
	}

	SceUID v=sceIoDread(fd,&de);
	char nameBuffer[256] ;
	
    while(v>0) {
	
		// See if matches current mask
		int len=strlen(de.d_name) ;
		for (int i=0;i<len;i++) {
			nameBuffer[i]=tolower(de.d_name[i]) ;
		}
		nameBuffer[len]=0 ;
		if (wildcardfit(mask,nameBuffer)) {

			std::string fullpath=path_ ;
			if (path_[strlen(path_)-1]!='/') {
				fullpath+="/" ;
			}
			fullpath+=de.d_name ;
		
			Path *path=new Path(fullpath.c_str()) ;
			Insert(path) ;

		}
        v=sceIoDread(fd,&de);
    }
	
	sceIoDclose(fd) ;

};

I_Dir *VITAFileSystem::Open(const char *path) {
    return new VITADir(path) ;
}

I_File *VITAFileSystem::Open(const char *path,char *mode) {
	
	int flags=0 ;
	
	switch(*mode) {
        case 'r':
            flags=SCE_O_RDONLY ;
            break ;
        case 'w':
            flags=SCE_O_WRONLY|SCE_O_CREAT|SCE_O_TRUNC ;
            break ;
        default:
            return 0 ;
    }

	SceUID file=sceIoOpen(path,flags, 0777) ;

	VITAFile *vitaFile=0 ;
	if (file>=0) {
		vitaFile=new VITAFile(file) ;
	}
	return vitaFile ;
}

FileType VITAFileSystem::GetFileType(const char *path) {

	struct stat attributes ;
	if (stat(path,&attributes)==0)
	{
		if (attributes.st_mode&S_IFDIR) return FT_DIR ;
		if (attributes.st_mode&S_IFREG) return FT_FILE ;
	}
	return FT_UNKNOWN ;

}

void VITAFileSystem::Delete(const char *path) {
	// sceIoRemove only handles files, folders need sceIoRmdir
	if (GetFileType(path)==FT_DIR) {
		sceIoRmdir(path);
	} else {
		sceIoRemove(path);
	}
}

Result VITAFileSystem::MakeDir(const char *path) {
	int retval = sceIoMkdir(path,0777);
  if (retval != 0)
  {
    std::ostringstream oss ;
    oss << "MakeDir failed with code " << retval;
    return Result(oss.str());
  }
  return Result::NoError;
}