#include <stdio.h>
#include "general.h"
#include "lifedef.h"
#include "calls.h"

void CopyMap(Grid_type map, Grid_type newmap)
{
	int row, col;
	for(row = 0; row < MAXROW; row++)
	{
		for(col = 0; col < MAXCOL; col++)
		{
			map[row][col] = newmap[row][col];
		}
	}
}

Boolean_type Enquire(void)
{
	int c;
	do {
		printf("Continue (y,n)\n");
		while((c = getchar()) == '\n');
	
	} while(c != 'y' && c!= 'Y' && c!= 'n' && c!= 'N');

	if(c == 'y' || c == 'Y')
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

void WriteMap(Grid_type map)
{
	int row, col;
	printf("\n\n");
	for(row = 0; row < MAXROW; row++)
	{
		for(col = 0; col < MAXCOL; col++)
		{
			if(map[row][col] == ALIVE)
			{
				printf("*");
			}
			else
			{
				printf("-");
			}
		}
		printf("\n");
	}
}

void Initialize(Grid_type map)
{
	int row, col;
	printf("The program is simulating game of life\n");

	for(row = 0; row < MAXROW; row++)
		for(col = 0; col < MAXCOL; col++)
			map[row][col] = DEAD;
	printf("For each line give a pair of coordinates for a living cell\n");
	printf("To terminate the list enter the special pair -1 -1\n");

	scanf("%d %d", &row, &col);
	while(row != -1 || col != -1)
	{
		if(row >=0 && row < MAXROW && col >= 0 && col < MAXCOL)
		{
			map[row][col] = ALIVE;
		}
		else
		{
			printf("The values you entered are not within range");
		}
		scanf("%d %d", &row, &col);

	}
}

int NeighbourCount(int row, int col, Grid_type map)
{
	int i, j;
	int rlow, rhigh;
	int clow, chigh;
	int count=0;

	if(row <= 0)
	{
		rlow = 0;
	}
	else
	{
		rlow = row -1;
	}

	if(row >= MAXROW-1)
	{
		rhigh = MAXROW-1;
	}
	else
	{
		rhigh = row+1;
	}

	if(col <= 0)
	{
		clow = 0;
	}
	else
	{
		clow = col - 1;

	}

	if(col >= MAXCOL-1)
	{
		chigh = MAXCOL-1;
	}
	else
	{
		chigh = col + 1;
	}

	for(i = rlow; i <= rhigh; i++)
	{
		for(j = clow; j <= chigh; j++)
		{
			if(map[i][j] == ALIVE)
			{
				count++;
			}
		}
	}
	if(map[row][col] == ALIVE)
	{
		count--;
	}
	/*count = 0;*/

	return count;
	
}


int main()
{
	
	int row, col;
	Grid_type map;
	Grid_type newmap;
	Initialize(map);
	WriteMap(map);

	do {
		for(row = 0; row < MAXROW; row++)
			for(col = 0; col < MAXCOL; col++)
			{
				switch((NeighbourCount(row, col, map))) {
					case 0:
					case 1:
						newmap[row][col] = DEAD;
						break;
					case 2:
						newmap[row][col] = map[row][col];
						break;
					case 3:
						newmap[row][col] = ALIVE;
						break;
					case 4:
					case 5:
					case 6:
					case 7:
					case 8:
						newmap[row][col] = DEAD;
				}
			}
				CopyMap(map, newmap);
				WriteMap(map);

	} while(Enquire());
	return 0;
}
