// student id: 2025201824
// please change the above line to your student id

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <unistd.h>

void printSummary(int hits, int misses, int evictions)
{
  printf("hits:%d misses:%d evictions:%d\n", hits, misses, evictions);
  FILE *output_fp = fopen(".csim_results", "w");
  assert(output_fp);
  fprintf(output_fp, "%d %d %d\n", hits, misses, evictions);
  fclose(output_fp);
}

void printHelp(const char *name)
{
  printf(
      "Usage: %s [-hv] -s <num> -E <num> -b <num> -t <file>\n"
      "Options:\n"
      "  -h         Print this help message.\n"
      "  -v         Optional verbose flag.\n"
      "  -s <num>   Number of set index bits.\n"
      "  -E <num>   Number of lines per set.\n"
      "  -b <num>   Number of block offset bits.\n"
      "  -t <file>  Trace file.\n\n"
      "Examples:\n"
      "  linux>  %s -s 4 -E 1 -b 4 -t traces/yi.trace\n"
      "  linux>  %s -v -s 8 -E 2 -b 4 -t traces/yi.trace\n",
      name, name, name);
}
void print_usage(const char *name){
  printf("Coming soon");
}
struct cache_line{
    int valid;
    unsigned long long tag;
    unsigned long long last;
};

int main(int argc, char *argv[])
{
  int hits=0;
  int evictions=0;
  int misses=0;
  int opt;
  int verbose_flag = 0;
  int s = -1, E = -1, b = -1;
  char *trace_file = NULL;
  while ((opt = getopt(argc, argv, "hvs:E:b:t:")) != -1) {
      switch (opt) {
          case 'h':
              printHelp(argv[0]);
              break;
          case 'v':
              verbose_flag = 1;
              break;
          case 's':
              s = atoi(optarg);
              break;
          case 'E':
              E = atoi(optarg);
              break;
          case 'b':
              b = atoi(optarg);
              break;
          case 't':
              trace_file = optarg;
              break;
          default:
              print_usage(argv[0]);
              return 1;
      }
  }
  if(verbose_flag) printf("running");
  int S = 1 << s;
  cache_line *cache=new cache_line[S * E]();

  FILE *fp = fopen(trace_file, "r");
  if (fp == NULL) {
    printf("Error:No such file");
      return 1;
  }
  char line[256];
  unsigned long long timer=0;
  while (fgets(line, sizeof(line), fp) != NULL) {
    char op;
    unsigned long long address;
    int size, reg_id;
    unsigned long long block_number;
    unsigned long long set_index;
    unsigned long long tag;
    if (sscanf(line, " %c %llx,%d %d",
              &op, &address, &size, &reg_id) != 4) {
        continue;
    }
    //printf("%c 0x%llx %d %d\n", op, address, size, reg_id);
    block_number = address >> b;
    //while(block_number <= ((address+size-1) >> b)){
      timer++;
      set_index = block_number & ((1ULL << s) - 1);
      tag = block_number >> s;
      int hit=0;
      if (op=='S'||op=='L'){
        unsigned long long first=timer;
        int first_index;
        for (int i = 0; i < E; ++i) {
          int index = set_index * E + i;
          if(cache[index].last<first){
            first_index=index;
            first=cache[index].last;
          }
          if (cache[index].valid && cache[index].tag == tag){
            hit++;
            cache[index].last=timer;
            break;
          }
        }
        if(hit==0){
          misses++;
          if(cache[first_index].valid){
            evictions++;
          }
          cache[first_index].valid=1;
          cache[first_index].last=timer;
          cache[first_index].tag=tag;
        }
      }
      hits+=hit;
      //block_number++;
    //}样例好像并不处理越块情况，如果启用这个while就可以处理了
  }
  fclose(fp);
  printSummary(hits,misses,evictions);
  delete[] cache;
  return 0;
}
