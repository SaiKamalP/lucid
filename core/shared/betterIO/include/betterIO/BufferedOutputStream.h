#pragma once

#include <cstring>
#include <memory>

#include "OutputStream.h"

namespace BetterIO {
class BufferOutputStream : public OutputStream {

  public:
    BufferOutputStream(std::shared_ptr<OutputStream> os, int bufferSize = 8196){
        capacity=bufferSize;
        buffer=new char[bufferSize];
        current=0;

        this->os=os;
    }

    void write(const int &byte) override{
        if(current>=capacity){
            flush();
        }
        buffer[current++]=byte;
    }

    void write(const char *data, int count) override{

        if(count<=capacity-current){
            // fast path
            memcpy(buffer+current, data, count);
            current+=count;
            return;
        }

        // slow path
        int written=0;
        while(count>0){
            flush();
            int writableChunkSize=std::min(capacity,count);

            memcpy(buffer, data+written, writableChunkSize);

            current+=writableChunkSize;
            count-=writableChunkSize;
            written+=writableChunkSize;
        }
    }

    void flush() override{
        if(!current){
            return;
        }

        os->write(buffer,current);
        current=0;
    }
    
private:
    int capacity;
    int current;
    char *buffer;
    std::shared_ptr<OutputStream> os;
};
} // namespace BetterIO
