#define WIDTH 320
#define HEIGHT 200

typedef struct {
	float x, y;
	unsigned char color;
} GrVertex;

void grGlideInit(void);
void grGlideInit_hook(void);
void grGlideShutdown(void);
int grSstVRetraceOn(void);
void grBufferClear(unsigned char color);
void grBufferSwap(int swapInterval);
void grBufferSwap_hook(void);
void grDrawPoint(const GrVertex *a);
void grDrawTriangle(const GrVertex *a, const GrVertex *b, const GrVertex *c);
void vertexPrint(const GrVertex *v);
void vertexRotate(GrVertex *v, GrVertex *o, float theta);
void vertexCopy(GrVertex *dst, const GrVertex *src);
