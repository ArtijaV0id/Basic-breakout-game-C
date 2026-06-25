// TODO: Add dynamic array of blocks
// Needed for individual blocks behaviour
typedef struct {
    Rectangle* item;
    size_t count;
    size_t size;
} BlocksArr;


//Todo: changle this loop to save rectangle data
void BlockGridArray(BlocksArr* block_arr, Rectangle* block, size_t size) {
    if(block_arr == NULL || block == NULL){
        perror("SOMETHING IS NULL!!");
        return;
    }

    Rectangle local_block = *block; // seg fault is here  
    for(int i = 0; i < size; i++){
        if(block_arr->count >= block_arr->size){
            if(block_arr->size == 0) {
                block_arr->size = 256;
            } else block_arr->size *= 2;

            block_arr->item = (Rectangle*)realloc(block_arr->item, block_arr->size * sizeof(Rectangle));
        }

        block_arr->item[block_arr->count++] = local_block;
    }
}

void DrawBlock(
    int block_posX,
    int block_posY,
    int block_width,
    int block_height,
    Color color
){
    DrawRectangle(
        block_posX,
        block_posY,
        block_width,
        block_height,
        color);
}