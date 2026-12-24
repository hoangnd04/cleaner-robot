#include "CRingBuffer.h"
#include <iostream>

using namespace std;

// Constructor: allocates the buffer on the heap
CRingBuffer::CRingBuffer(int size) {
	if (size < 0) {
		m_size = 10;
	}
	else {
		m_size = size;
	}
	m_pBuffer = new RB_content_t[m_size];
	m_idxWrite = 0;
	m_idxRead = 0;
	m_fillLevel = 0;
}

// Destructor: frees the buffer
CRingBuffer::~CRingBuffer() {
	delete[] m_pBuffer;
}

// Writes an element; returns false if the buffer is full
bool CRingBuffer::put(RB_content_t data) {
	if (m_fillLevel == m_size) {
		return false;
	}
	else {
		m_pBuffer[m_idxWrite] = data;
		m_fillLevel++;
		m_idxWrite = (m_idxWrite + 1) % m_size;
		return true;
	}
}

// Reads the oldest element; returns false if the buffer is empty
bool CRingBuffer::get(RB_content_t& data) {
	if (m_fillLevel == 0) {
		return false;
	}
	else {
		data = m_pBuffer[m_idxRead];
		m_fillLevel--;
		m_idxRead = (m_idxRead + 1) % m_size;
		return true;
	}
}

// Prints the state and all stored elements
void CRingBuffer::print() const {
	if (m_fillLevel != 0) {
		unsigned short idx = m_idxRead;
		unsigned short fake_M_fill = m_fillLevel;
		cout << "Ringbuffer:" << endl;
		cout << "Size:  " << m_size << endl;
		cout << "Filllevel:  " << m_fillLevel << endl;
		cout << "Readindex:  " << m_idxRead << endl;
		cout << "Writeindex:" << m_idxWrite << endl;
		cout << "Inhalt:" << endl;
		while (fake_M_fill != 0) {
			cout << m_pBuffer[idx] << endl;
			idx = (idx + 1) % m_size;
			fake_M_fill--;
		}

	}
	else {
		cout << "Puffer leer!!" << endl;
	}
}
// Resets the buffer to empty
void CRingBuffer::clear() {
	m_idxWrite = 0;
	m_idxRead = 0;
	m_fillLevel = 0;
}

// Copy constructor: creates a deep copy
CRingBuffer::CRingBuffer(const CRingBuffer& other) {
	m_size = other.m_size;
	m_idxWrite = other.m_idxWrite;
	m_idxRead = other.m_idxRead;
	m_fillLevel = other.m_fillLevel;
	m_pBuffer = new RB_content_t[m_size];
	for (int i = 0; i < m_size; i++) {
		m_pBuffer[i] = other.m_pBuffer[i];
	}
}

bool CRingBuffer::operator+=(RB_content_t data) {
	return put(data);
}

bool CRingBuffer::operator-=(RB_content_t& data) {
	return get(data);
}


// Assignment operator: creates a deep copy and resizes the buffer if needed
CRingBuffer& CRingBuffer::operator=(const CRingBuffer& other)
{
	if (this == &other) {
		return *this;
	}
	if (m_size != other.m_size) {
		delete[] m_pBuffer;
		m_size = other.m_size;
		m_pBuffer = new RB_content_t[m_size];
	}
	m_idxWrite = other.m_idxWrite;
	m_idxRead = other.m_idxRead;
	m_fillLevel = other.m_fillLevel;
	for (int i = 0; i < m_size; i++) {
		m_pBuffer[i] = other.m_pBuffer[i];
	}
	return *this;
}

unsigned short CRingBuffer::getFillLevel() const
{
	return m_fillLevel;
}
