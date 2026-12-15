#include <Resources/mesh.h>
#include <RHI/Include/i_buffer.h>

Mesh::~Mesh()
{
	vertexBuffer.reset();
	indexBuffer.reset();
}
