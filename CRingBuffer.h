#ifndef CRINGBUFFER_H_
#define CRINGBUFFER_H_

#include "CCoordinate.h"

typedef CCoordinate RB_content_t;

class CRingBuffer
{

private:
	RB_content_t* m_pBuffer;
	unsigned short m_size;
	unsigned short m_idxWrite;
	unsigned short m_idxRead;
	unsigned short m_fillLevel;
public:
	CRingBuffer(int size = 10);
	CRingBuffer(const CRingBuffer& other);
	virtual ~CRingBuffer();
	bool put(RB_content_t data);
	bool get(RB_content_t& data);
	void print() const;
	void clear();
	bool operator+=(RB_content_t data);
	bool operator-=(RB_content_t& data);
	CRingBuffer& operator=(const CRingBuffer& other);
	unsigned short getFillLevel() const;

};

#endif /*CRINGBUFFER_H_*/
