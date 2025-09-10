SimpLinR <- function(x, y){
  #library necessary dependencies
  library(Rcpp)
  library(RcppArmadillo)

  #some precursory checks
  if(length(x)!=length(y)){
    stop("Dimensions of response and predictor variables are not the same.")
  }

  if(is.numeric(x)!= TRUE | is.numeric(y) !=TRUE){
    stop("Either response or predictor variable is not of numeric type.")
  }

  if(length(x) <= 2 | length(y)<=2){
    stop("Either the response or predictor variable has dimension 2,
         code will not run")
  }

  #run RCPP code
  est <- SimpLinCpp(x,y)

 return(est)
}
