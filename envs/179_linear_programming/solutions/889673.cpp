#include <algorithm>
#include <cassert>
#include <iomanip>
#include <iostream>
#include <limits>
// UOJ #179: maximize c*x subject to A*x <= b and x >= 0.
class lp{
	private:
	enum{
		MAX_N=20,MAX_M=20};
	// Every scaled tableau entry is a determinant of order at most 21.
	// Row norms are < 2^9, so entries are < 2^189 and pivot numerators
	// (a difference of two products) are < 2^379 in absolute value.
	struct Integer{
		typedef unsigned long Word;
		enum{
			BITS=std::numeric_limits<Word>::digits>=64?32:16,CAPACITY=(384+BITS-1)/BITS};
		Word digits[CAPACITY];
		int used;
		bool negative;
		explicit Integer(int value=0):digits(),used(value!=0),negative(value<0){
			digits[0]=static_cast<Word>(value<0?-value:value);
		}
		static Word mask(){
			return(1UL<<BITS)-1;
		}
		void trim(){
			while(used>0&&digits[used-1]==0)--used;
			if(used==0)negative=false;
		}
		int sign()const{
			return used==0?0:(negative?-1:1);
		}
		void negate(){
			if(used!=0)negative=!negative;
		}
		int compare_magnitude(const Integer&other)const{
			if(used!=other.used)return used<other.used?-1:1;
			for(int i=used-1;i>=0;--i){
				if(digits[i]!=other.digits[i])return digits[i]<other.digits[i]?-1:1;
			}
			return 0;
		}
		int compare(const Integer&other)const{
			if(negative!=other.negative)return negative?-1:1;
			const int order=compare_magnitude(other);
			return negative?-order:order;
		}
		Integer operator-(const Integer&other)const{
			Integer result;
			if(negative!=other.negative){
				const int count=std::max(used,other.used);
				Word carry=0;
				for(int i=0;i<count;++i){
					const Word a=i<used?digits[i]:0;
					const Word b=i<other.used?other.digits[i]:0;
					const Word sum=a+b+carry;
					result.digits[i]=sum&mask();
					carry=sum>>BITS;
				}
				result.used=count;
				if(carry!=0){
					assert(result.used<CAPACITY);
					result.digits[result.used++]=carry;
				}
				result.negative=negative;
				return result;
			}
			const int order=compare_magnitude(other);
			if(order==0)return result;
			const Integer&larger=order>0?*this:other;
			const Integer&smaller=order>0?other:*this;
			Word borrow=0;
			for(int i=0;i<larger.used;++i){
				const Word a=larger.digits[i];
				const Word b=(i<smaller.used?smaller.digits[i]:0)+borrow;
				result.digits[i]=(a-b)&mask();
				borrow=a<b;
			}
			result.used=larger.used;
			result.negative=order>0?negative:!negative;
			result.trim();
			return result;
		}
		Integer operator*(const Integer&other)const{
			Integer result;
			if(used==0||other.used==0)return result;
			assert(used+other.used<=CAPACITY);
			for(int i=0;i<used;++i){
				Word carry=0;
				for(int j=0;j<other.used;++j){
					// The largest possible sum is base^2 - 1.
					const Word value=digits[i]*other.digits[j]+result.digits[i+j]+carry;
					result.digits[i+j]=value&mask();
					carry=value>>BITS;
				}
				result.digits[i+other.used]=carry;
			}
			result.used=used+other.used;
			result.negative=negative!=other.negative;
			result.trim();
			return result;
		}
		Integer shifted_right(int words,int bits)const{
			assert(used>words);
#ifndef NDEBUG
			for(int i=0;i<words;++i)assert(digits[i]==0);
			assert((digits[words]&((1UL<<bits)-1))==0);
#endif
			Integer result;
			result.used=used-words;
			result.negative=negative;
			for(int i=0;i<result.used;++i){
				const Word low=digits[i+words]>>bits;
				const Word high=i+words+1<used?digits[i+words+1]:0;
				result.digits[i]=low|((high<<(BITS-bits))&mask());
			}
			result.trim();
			return result;
		}
		long double to_real()const{
			const long double base=static_cast<long double>(1UL<<BITS);
			long double value=0;
			for(int i=used-1;i>=0;--i)value=value*base+digits[i];
			return negative?-value:value;
		}
	};
	// The divisor is shared by every update in a pivot. For a multiword
	// divisor, remove powers of two and invert its low word modulo the base.
	struct ExactDivisor{
		typedef Integer::Word Word;
		Integer divisor;
		int shift_words;
		int shift_bits;
		Word inverse;
		explicit ExactDivisor(const Integer&denominator):divisor(denominator),shift_words(0),shift_bits(0),inverse(1){
			assert(denominator.sign()>0);
			if(denominator.used==1)return;
			while(denominator.digits[shift_words]==0)++shift_words;
			Word low=denominator.digits[shift_words];
			while((low&1UL)==0){
				low>>=1;
				++shift_bits;
			}
			divisor=denominator.shifted_right(shift_words,shift_bits);
			low=divisor.digits[0];
			for(int valid_bits=1;valid_bits<Integer::BITS;valid_bits*=2)inverse*=2UL-low*inverse;
		}
		Integer divide(const Integer&numerator)const{
			if(numerator.used==0)return numerator;
			Integer residue=shift_words==0&&shift_bits==0?numerator:numerator.shifted_right(shift_words,shift_bits);
			if(divisor.used==1&&divisor.digits[0]==1)return residue;
			Integer quotient;
			quotient.negative=residue.negative;
			if(divisor.used==1){
				quotient.used=residue.used;
				const Word denominator=divisor.digits[0];
				Word remainder=0;
				for(int i=residue.used-1;i>=0;--i){
					const Word value=(remainder<<Integer::BITS)|residue.digits[i];
					quotient.digits[i]=value/denominator;
					remainder=value%denominator;
				}
				assert(remainder==0);
			}else{
				// Read quotient words from low to high. Subtract q_i*d from
				// the residue at offset i, zeroing its word i. Exactness
				// ensures each quotient prefix is at most the full quotient.
				quotient.used=residue.used-divisor.used+1;
				assert(quotient.used>0);
				for(int i=0;i<quotient.used;++i){
					const Word digit=(residue.digits[i]*inverse)&Integer::mask();
					quotient.digits[i]=digit;
					if(digit==0)continue;
					Word carry=0;
					for(int j=0;j<divisor.used;++j){
						const Word product=digit*divisor.digits[j]+carry;
						const Word old=residue.digits[i+j];
						const Word removed=product&Integer::mask();
						residue.digits[i+j]=(old-removed)&Integer::mask();
						carry=(product>>Integer::BITS)+(old<removed);
					}
					for(int k=i+divisor.used;carry!=0;++k){
						assert(k<residue.used);
						const Word old=residue.digits[k];
						residue.digits[k]=(old-carry)&Integer::mask();
						carry=old<carry;
					}
					assert(residue.digits[i]==0);
				}
				residue.trim();
				assert(residue.used==0);
			}
			quotient.trim();
			return quotient;
		}
	};
	public:
	enum Status{
		OPTIMAL,INFEASIBLE,UNBOUNDED};
	lp(int variables,int constraints):n(variables),m(constraints),denominator(1){
		for(int i=0;i<m;++i){
			basic[i]=n+i;
			table[i][n]=Integer(-1);
		}
		for(int j=0;j<=n;++j)nonbasic[j]=j;
		nonbasic[n]=n+m;
		table[m+1][n]=Integer(1);
		// Phase I maximizes -u.
	}
	void set_cost(int j,int c){
		table[m][j]=Integer(-c);
	}
	void set_coefficient(int i,int j,int a){
		table[i][j]=Integer(a);
	}
	void set_bound(int i,int b){
		table[i][n+1]=Integer(b);
	}
	Status solve(){
		const int rhs=n+1;
		int lowest=0;
		for(int i=1;i<m;++i){
			if(table[i][rhs].compare(table[lowest][rhs])<0)lowest=i;
		}
		if(table[lowest][rhs].sign()<0){
			// A*x + slack - u = b. One pivot gives u = -min(b), slack >= 0.
			pivot(lowest,n);
			const bool phase_one_bounded=simplex(m+1);
			assert(phase_one_bounded);
			if(!phase_one_bounded||table[m+1][rhs].sign()<0)return INFEASIBLE;
			for(int i=0;i<m;++i){
				if(basic[i]!=n+m)continue;
				// u = 0. The original columns contain the slack identity,
				// so some nonbasic original column has a nonzero entry here.
				int enter=0;
				while(enter<=n&&table[i][enter].sign()==0)++enter;
				assert(enter<=n);
				pivot(i,enter);
				break;
			}
		}
		return simplex(m)?OPTIMAL:UNBOUNDED;
	}
	void write_optimum(std::ostream&out,bool write_solution)const{
		const long double scale=denominator.to_real();
		out<<std::setprecision(std::numeric_limits<long double>::digits10+3)<<table[m][n+1].to_real()/scale<<'\n';
		if(!write_solution)return;
		long double solution[MAX_N]={
			0};
		for(int i=0;i<m;++i){
			if(basic[i]<n)solution[basic[i]]=table[i][n+1].to_real()/scale;
		}
		for(int j=0;j<n;++j){
			if(j!=0)out<<' ';
			out<<solution[j];
		}
		out<<'\n';
	}
	private:
	int n,m;
	int basic[MAX_M],nonbasic[MAX_N+1];
	Integer table[MAX_M+2][MAX_N+2];
	Integer denominator;
	void pivot(int row,int column){
		Integer next_denominator=table[row][column];
		assert(next_denominator.sign()!=0);
		const bool negative_pivot=next_denominator.sign()<0;
		if(negative_pivot)next_denominator.negate();
		const ExactDivisor divide_by(denominator);
		const bool same_scale=next_denominator.compare(denominator)==0;
		// Keep the pivot row intact while updating every other row.
		for(int i=0;i<m+2;++i){
			if(i==row)continue;
			Integer factor=table[i][column];
			if(factor.sign()==0&&same_scale)continue;
			if(negative_pivot)factor.negate();
			for(int j=0;j<n+2;++j){
				if(j==column)continue;
				table[i][j]=divide_by.divide(table[i][j]*next_denominator-factor*table[row][j]);
			}
			factor.negate();
			table[i][column]=factor;
		}
		table[row][column]=denominator;
		if(negative_pivot){
			for(int j=0;j<n+2;++j)table[row][j].negate();
		}
		denominator=next_denominator;
		std::swap(basic[row],nonbasic[column]);
	}
	bool simplex(int objective){
		const int rhs=n+1;
		for(int pivots=0;;){
			// Use Dantzig pricing for an initial, bounded number of pivots.
			// Bland's rule then gives termination even on cycling instances.
			const bool bland=pivots==64;
			int enter=-1;
			for(int j=0;j<=n;++j){
				if(objective==m&&nonbasic[j]==n+m)continue;
				if(table[objective][j].sign()>=0)continue;
				const int order=enter<0||bland?0:table[objective][j].compare(table[objective][enter]);
				if(enter<0||order<0||(order==0&&nonbasic[j]<nonbasic[enter]))enter=j;
			}
			if(enter<0)return true;
			int leave=-1;
			for(int i=0;i<m;++i){
				if(table[i][enter].sign()<=0)continue;
				if(leave<0){
					leave=i;
					continue;
				}
				const Integer lhs=table[i][rhs]*table[leave][enter];
				const Integer rhs_product=table[leave][rhs]*table[i][enter];
				const int order=lhs.compare(rhs_product);
				if(order<0||(order==0&&basic[i]<basic[leave]))leave=i;
			}
			if(leave<0)return false;
			pivot(leave,enter);
			if(!bland)++pivots;
		}
	}
};
int main(){
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	int n,m,t;
	if(!(std::cin>>n>>m>>t))return 0;
	lp solver(n,m);
	int value;
	for(int j=0;j<n;++j){
		std::cin>>value;
		solver.set_cost(j,value);
	}
	for(int i=0;i<m;++i){
		for(int j=0;j<n;++j){
			std::cin>>value;
			solver.set_coefficient(i,j,value);
		}
		std::cin>>value;
		solver.set_bound(i,value);
	}
	const lp::Status status=solver.solve();
	if(status==lp::INFEASIBLE)std::cout<<"Infeasible\n";
	else if(status==lp::UNBOUNDED)std::cout<<"Unbounded\n";
	else solver.write_optimum(std::cout,t==1);
	return 0;
}

