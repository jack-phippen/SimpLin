// [[Rcpp::depends(RcppArmadillo)]]
#include <RcppArmadillo.h>
using namespace Rcpp;
// [[Rcpp::depends]]
// [[Rcpp::depends(RcppArmadillo)]]
// [[Rcpp::export]]

List SimpLinCpp(arma::vec x, arma::vec y){
  //find length
  int n = y.size();

  //add column of 1's to X (and fill in matrix with observed data)
  arma::mat X(n,2,arma::fill::ones);
  for (int i = 0; i<n;++i){
    X(i,1)=x(i);
  }

  //find beta hat estimates
  arma::vec betaHat = solve(X,y);
  double b0 = betaHat(0);
  double b1 = betaHat(1);

  //find fitted values
  arma::vec yHat = X*betaHat;

  //find residuals
  arma::vec rez = y-yHat;

  //calc. MSE and sample variance for beta coeff.
  double MSE = arma::as_scalar(rez.t()*rez)/(n-2);

  //find standard errors for beta estimates
  arma::mat cov(2,2,arma::fill::zeros);
  cov = MSE*arma::inv((X.t()*X));

  double b0SE = sqrt(cov(0,0));
  double b1SE = sqrt(cov(1,1));

  //find 95% conf. int
  arma::vec probs = {.025,.975};
  arma::vec critVal(2); critVal.zeros();

  for(int j=0;j<=1;++j){
    critVal(j) = R::qt(probs(j), n-2,true, false);}

  arma::rowvec b0conf = {b0+critVal[0]*b0SE, b0+critVal[1]*b0SE};
  arma::rowvec b1conf = {b1+critVal[0]*b1SE, b1+critVal[1]*b1SE};

  //return final list of coefficients, st. error terms, 95% conf intervals,
  //etc.
  List  finalList = List::create(_["coefficients"]=betaHat,
                                 _["b0SE"]=b0SE,
                                 _["b0conf"]=b0conf,
                                 _["b1SE"]=b1SE,
                                 _["b1conf"]=b1conf,
                                 _["residuals"]=rez,
                                 _["fitted vals"]=yHat);

  return finalList;
}

