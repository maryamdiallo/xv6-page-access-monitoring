#include "types.h"
#include "stat.h"
#include "user.h"

#define PGSIZE 4096

int
countbits(uint mask)
{
	int count = 0;
	while(mask){
		count += mask & 1;
		mask >>= 1;
	}
	return count;
}

int
main(void)
{
	char *raw;
	volatile char *base;
	uint mask;
	int i, j, mode;

	raw = sbrk(17 * PGSIZE); 

	if(raw == (char*)-1)
		exit();

	base = (volatile char*)
		(((uint)raw +PGSIZE -1) & ~(PGSIZE -1));

	for(mode = 0; mode < 2; mode++){
		if(mode ==0)
			printf(1, "Concentrated access\n");
		else
			printf(1, "Spread-out access\n");

		if(pgaccess((void*)base, 16, &mask) < 0)
			exit();
		for(i = 1; i <= 10; i++){
			for(j = 0; j < 16; j++){
				if(mode == 0)
					base[(j % 2) * PGSIZE] = 1;
				else
					base[j * PGSIZE] = 1;
			}

			if(pgaccess((void*)base, 16, &mask) < 0){
				printf(1, "Measurement failed\n");
				exit();
			}

			printf(1, "Interval %d: %d pages, mask 0x%x\n",
					i, countbits(mask), mask);
		}
	}
	exit();
}

