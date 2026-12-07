long read(int fd, void* buf, long cnt) {
  long ret;
  asm volatile("syscall":"=a"(ret):"0"(0L),"D"(fd),"S"(buf),"d"(cnt):"rcx","r11","memory","cc");
  return ret;
}

long write(int fd, const void* buf, long cnt) {
  long ret;
  asm volatile("syscall":"=a"(ret):"0"(1L),"D"(fd),"S"(buf),"d"(cnt):"rcx","r11","memory","cc");
  return ret;
}

extern "C" void __libc_start_main() {
  char buf[1 << 16], *rp = buf + (1 << 16), w = 0;

  auto rc = [&]() {
    if(rp == buf + (1 << 16)) read(0, rp = buf, 1 << 16);
    return *rp++;
  };
  auto ri = [&]() {
    int tmp = 0;
    for(char c = rc();c & 16;c = rc()) tmp = tmp * 10 + c - 48;
    return tmp;
  };

  int ans = 0;

  do buf[9 - ++w] = ans % 10 + 48;
  while(ans /= 10);
  write(1, buf + 9 - w, w);
  asm volatile("syscall"::"a"(231L),"D"(0):"rcx","r11","memory","cc");
} int main() {}