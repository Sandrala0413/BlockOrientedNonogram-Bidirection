#include "probsolver.h"
#include <algorithm>
#define ZERO 0x1555555555555
#define ONE 0x2AAAAAAAAAAAA
#define CHECK11(x) (ZERO^(((~x)&ZERO)|(((~x)&ONE)>>1)))

int NonogramSolver::doSolve(int *data)
{
	Board b,b_row,b_col;
	ls.load(data);
	fp.clear();

	if( SOLVED != fp2( fp , ls , b ) )
	{
		finish = false;
		times = 0;
		thres = 20;
		sw = 0;
		max_depth = 0;
		MEMSET_ZERO(depth_rec);
		
		fp_b = b;
		storeWay();
		//sort(way, way+25, Way::cmp);
		//sort(way+25, way+50, Way::cmp);
		treeTOdfs();//* 
		dfs_stack(fp,ls,b,0,1);//*
	}

	if( finish != true )
	{
		printf("Error: ALL CONFLICT\n");
		return 0;
	}

	return 1;
}

void NonogramSolver::setMethod(int n)
{
	fp.method = n;
}

//存給sort用
void NonogramSolver::storeWay()
{
	memset(way,0,sizeof(way));
	
	for(int i=0;i<50;i++)
	{
		way[i].row = i;
		way[i].cnt = dp[ls.clue[i].count][ls.clue[i].free0];
	}
}

//sort
bool NonogramSolver::Way::cmp(const Way &w1, const Way &w2)
{
	return w1.cnt < w2.cnt;
}


//算重複組合 
void NonogramSolver::H()
{
	for(int i=1;i<26;i++)
	{
		dp[i][0]=1;
		dp[0][i]=1;
	}
	for(int i=1;i<26;i++)
	{
		for(int j=1;j<26;j++)
		{
			dp[i][j]=dp[i-1][j]+dp[i][j-1];
		}
	}
	
}

//生成樹節點(每種可能組合)先trans再去做DFS---------------------- 
void NonogramSolver::treeTOdfs()
{
	memset(node,0,sizeof(node));
	memset(arr,-1,sizeof(arr));
	memset(com,0,sizeof(com));
	
	t=0;
    int tmp[14] = {0};
	for(int i=0;i<25+25;i++)
    {
        set(ls.clue[i].count+1,ls.clue[i].free0,0,tmp,arr);
    }
    
    /*//印arr
	for(int i=0;i<t;i++)
	{
		for(int j=0;j<14;j++)
		{
			//if(arr[i][j]!=-1)
				printf("%d ",arr[i][j]);
		}
		printf("\n");
	}  */
	
    int temp=0;
	for(int i=0;i<25+25;i++)
	{
		int count = dp[ls.clue[i].count][ls.clue[i].free0];
		for(int j=0;j<count;j++)
		{
			node[i][j]=temp;
			temp++;
		}
	}
	/*//印node
	for(int i=0+25;i<25+25;i++)
	{
		int count = dp[ls.clue[i].count][ls.clue[i].free0];
		for(int j=0;j<count;j++)
		{
			printf("%d ",node[i][j]);
		}
		printf("\n");
	}*/
	
}

//n=幾個空格,m=自由空格,t=幾種列舉,arr=所有的列舉
void NonogramSolver::set(int n,int m,int d,int tmp[14],int (&arr)[12597000][14])//*
{
	if(d == n) 
    {
		if(m > 0) return;
        for(int i=0; i<n; i++)
            arr[t][i] = tmp[i];
        t++; return;
    }
    for(int i=0; i<=m; i++) //for(int i=m;i>=0;i--)
    {
        tmp[d] = i;
        set(n, m-i, d+1, tmp, arr);
    }
}


void NonogramSolver::trans(int i,int countH)//arr轉換存成trans_arr/com
{  
	int k=0,r=0;

	int count1=(ls.clue[i].count+1);
	for(int jj=0;jj<count1;jj++)//arr[i]數量
	{
		if(k>=25)//超過邊界
			break;
		int count2=arr_num[i][jj];
		for(int xx=0;xx<count2 && k<25;xx++)
		{
			__SET(com[node[i][countH]] , k , BIT_ZERO);
			k++;
		}
		int count3=ls.clue[i].num[r];
		for(int y=0;y<count3 && k<25;y++)
		{
			__SET(com[node[i][countH]] , k , BIT_ONE);
			k++;
		}
		r++;
		//if(k>=SIZE)//超過邊界
		//	break;
		if(ls.clue[i].count>1 && k<25)//有多組提示(提示間放空格)
		{
			__SET(com[node[i][countH]] , k , BIT_ZERO);
			k++;
		}
	}
	//強制讓第26格(25格左邊)變00 
	__SET(com[node[i][countH]] , 25 , 0x0LL);
}


void NonogramSolver::dfs_stack(FullyProbe& fp,LineSolve& ls,Board b,int depth,int col_OR_row) //col=1,row=0
{
	
		if(finish)
			return;
	

		if( depth > max_depth )
			max_depth = depth;

		times++;
		int res;
		
		//挪移
		Board tempB;
		
		//col---------------------------------
		if(col_OR_row==1)
		{
			
	        for(int j=0;!finish && j<way[depth].cnt;j++)// 
	        {	
				uint64_t temp = com[node[way[depth].row][j]];
				if(!temp)
				{
					for(int k=0;;k++)
					{
						if(arr[node[way[depth].row][j]][k]==-1)
							break;
						arr_num[way[depth].row][k]=arr[node[way[depth].row][j]][k];
					}
					trans(way[depth].row,j);
					temp = com[node[way[depth].row][j]];
					
				}
				
	        	
	            if( (temp | getLine(b,way[depth].row)) ^ getLine(b,way[depth].row)  )
	            {
	                continue;
	            }
	             
	            tempB = b;
	            setLine(b,way[depth].row,temp);
	            
	            
				res = fp2( fp , ls , b );
				
				if( res == SOLVED )
				{
					finish = true;
					return;
				}
		
				if( res == CONFLICT )
				{
					b = tempB;
					continue;
				}
	        	
	            dfs_stack(fp,ls,b,depth,0);
	            
	            for(int k=depth; k<25; ++k) setLine(b,way[k].row, getLine(tempB,way[k].row));
	            
	            if(finish)
	            	return;
	        }
	        //col end---------------------------------
		}
		else
		{
			//row---------------------------------
			
			for(int j=0;!finish && j<way[depth+25].cnt ;j++)// 
	        {	
				uint64_t temp = com[node[way[depth+25].row][j]];
				if(!temp)
				{
					for(int k=0;;k++)
					{
						if(arr[node[way[depth+25].row][j]][k]==-1)
							break;
						arr_num[way[depth+25].row][k]=arr[node[way[depth+25].row][j]][k];
					}
					trans(way[depth+25].row,j);
					temp = com[node[way[depth+25].row][j]];
					
				}
				
	        	
	            if( (temp | getLine(b,way[depth+25].row)) ^ getLine(b,way[depth+25].row)  )
	            {
	                continue;
	            }
	             
	            tempB = b;
	            setLine(b,way[depth+25].row,temp);
	            
	            
				res = fp2( fp , ls , b );
				
				if( res == SOLVED )
				{
					finish = true;
					return;
				}
		
				if( res == CONFLICT )
				{
					b = tempB;
					continue;
				}
	        	
	            dfs_stack(fp,ls,b,depth+1,1);
	            
	            for(int k=depth+25; k<50; ++k) setLine(b,way[k].row, getLine(tempB,way[k].row));
	            
	            if(finish)
	            	return;
	        }
	        //row end---------------------------------
		}
}

/*void NonogramSolver::dfs_stack(FullyProbe& fp,LineSolve& ls,Board b,int depth)
{
	
		if(finish)
			return;
	
		if(!CHECK11(getLine(b,way[depth].row)))
		{
			dfs_stack(fp,ls,b,depth+1);
		}
			

		if( depth > max_depth )
			max_depth = depth;

		times++;
		int res;
		
		//挪移
		Board tempB;
		
        for(int j=0;!finish && j<way[depth].cnt ;j++)// 
        {	
			uint64_t temp = com[node[way[depth].row][j]];
			if(!temp)
			{
				for(int k=0;;k++)
				{
					if(arr[node[way[depth].row][j]][k]==-1)
						break;
					arr_num[way[depth].row-25][k]=arr[node[way[depth].row][j]][k];
				}
				trans(way[depth].row,j);
				temp = com[node[way[depth].row][j]];
				
			}
			
        	
            if( (temp | getLine(b,way[depth].row)) ^ getLine(b,way[depth].row)  )
            {
                continue;
            }
             
            tempB = b;
            setLine(b,way[depth].row,temp);
            
            
			res = fp2( fp , ls , b );
			
			if( res == SOLVED )
			{
				finish = true;
				return;
			}
	
			if( res == CONFLICT )
			{
				b = tempB;
				continue;
			}
        	
            dfs_stack(fp,ls,b,depth+1);
            
            for(int k=depth; k<50; ++k) setLine(b,way[k].row, getLine(tempB,way[k].row));
            
            if(finish)
            	return;
        }
}*/ 
/* 
void NonogramSolver::dfs( FullyProbe& fp , LineSolve& ls , Board b )
{
	queue[sw].push_back(b);

	while(1)
	{
		//cout << queue[sw].size() << endl;
		times++;
		if( queue[sw].size() == 0 )
			sw = sw==1?0:1;
		Board current = queue[sw].back();
		queue[sw].pop_back();

		if( 0 ) // times % thres == 0 )
		{
			//if(times>=1000)printf("SW! %d\n",times);
			thres *= 2;
			int nsw = sw==1 ? 0 : 1;
			if( queue[nsw].size() != 0 )
			{
				queue[sw].push_back(current);
				current = queue[sw].front();
				queue[sw].pop_front();
			}
			sw = nsw;
		}

#ifdef MIRROR
		if( times % 1000 == 1 )
		{
			//puts("Fix");
			mirror t( fp , current , PATTERN_DROP_THRESHOLD );
			if( true == t.generatePattern(current , MAX_PERM) )
			{
				for( auto subBoard : t.pattern )
					queue.push_back(subBoard);
				current = queue.back();
				queue.pop_back();
			}
		}
#endif

		int res = fp2( fp , ls , current );
		if( res == SOLVED )
		{
			finish = true;
			return;
		}

		if( res == CONFLICT )
			continue;

		queue[sw].push_back(fp.max_g1);
		queue[sw].push_back(fp.max_g0);

		if( finish == true )
			return;
	}
}*/ 


