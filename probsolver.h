#ifndef PROB_SOLVER_H
#define PROB_SOLVER_H

#include <deque>

#include "board.h"
#include "scanner.h"
#include "linesolve.h"
#include "fullyprobe.h"
#include "help.h"
#include "mirror.h"

using std::deque;

class NonogramSolver
{
	public:
		NonogramSolver() {}
		int doSolve(int *data);
		void setMethod(int n);
		void dfs(FullyProbe&,LineSolve&,Board);	
		void dfs_stack(FullyProbe&,LineSolve&,Board,int,int);//*
		Board getSolvedBoard(){ return ls.solvedBoard; }
		
		struct Way
		{
			int row; //25-49列
			int cnt; //每列組合數
			static bool cmp(const Way &w1, const Way &w2);
		};
		Way way[50];
		void H();//*
		void treeTOdfs();//*
		void set(int n,int m,int d,int tmp[14],int (&arr)[12597000][14]);//*
		void trans(int row,int countH);//*
		void storeWay();
		
		static int dp[26][26];//*long long 
		static int t;//*
		static int arr[12597000][14];//*
		static uint64_t com[12597000];//*用位元表示的每列組合
		static int node[26+25][600000];//*把arr按照每列順序編號
		static int trans_arr[1259700][25];//轉換好的所有列所有組合(50388*25)
		static Board fp_b;//*
		int arr_num[50][14];//每行每列一種組合
		
	private:
		LineSolve ls;
		FullyProbe fp;
		bool finish;
		int times;
		int thres;
		int sw;
		deque<Board> queue[2];
		int depth_rec[626];
		int max_depth;
};

#endif

