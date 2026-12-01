#include <GameFramework/Actor.h>
#include <simple_uuid.h>
#include <char_buffer_extension.h>
#include <assert.h>
FActor::FActor()  
{
    auto& buf = *FCharBuffer::GetThreadSingleton();
    auto bres = GenHexUUID(buf);
    assert(bres);
    ID= buf.View();
}

FActor::~FActor()
{
}