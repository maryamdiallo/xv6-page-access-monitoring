#include "types.h"
#include "stat.h"
#include "user.h"

#define PGSIZE 4096

int
main(void)
{
	char *raw;
	volatile char * base;
	uint mask;
	int result;

	raw = sbrk(33 * PGSIZE);

	if(raw == (char*)-1){
		printf(1, "Allocation failed\n");
		exit();
	}

	base = (volatile char*)
		(((uint)raw +PGSIZE -1) & ~(PGSIZE -1));
	pgaccess((void*)base, 32, &mask);

	(void)base[0];
	base[3 * PGSIZE] = 1;
	base[7 * PGSIZE] = 1;

	pgaccess((void*)base, 8, &mask);
	printf(1, "Test 1: 0x%x\n", mask);

	pgaccess((void*)base, 8, &mask);
	printf(1, "Test 2: 0x%x\n", mask);

	base[3 * PGSIZE] =1;
	pgaccess((void*)base, 8, &mask);
	printf(1, "Test 3: 0x%x\n", mask);

	pgaccess((void*)base, 32, &mask);
	base[31 * PGSIZE] =1;
	pgaccess((void*)base, 32, &mask);
	printf(1, "Test 4: 0x%x\n", mask);

	printf(1, "Unaligned: %d\n",
			pgaccess((void*)(base +1), 8, &mask));

	printf(1, "Count 0: %d\n",
			pgaccess((void*)base, 0, &mask));

	printf(1, "Count 33: %d\n",
			pgaccess((void*)base, 33, &mask));

	printf(1, "Invalid pointer: %d\n",
			pgaccess((void*)base, 8, (uint*)0xffffffff));

	pgaccess((void*)base, 8, &mask);
	base[3 * PGSIZE] =1;

	result = pgaccess((void*)base, 8,
			(uint*)0xffffffff);

	printf(1, "Failed call: %d\n", result);

	pgaccess((void*)base, 8, &mask);
	printf(1, "Retry: 0x%x\n", mask);

	exit();
}


