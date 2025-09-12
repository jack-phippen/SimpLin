#' Simple Linear Regression Wrapper
#'
#' Performs a simple linear regression on numeric vectors `x` and `y`
#' using an underlying C++ implementation (`SimpLinCpp`).
#' Includes basic input checks for length and numeric type.
#'
#' @param x Numeric vector of predictor values.
#' @param y Numeric vector of response values.
#'
#' @return A list (or object) returned by `SimpLinCpp` containing
#' estimated regression parameters.
#'
#' @details
#' This function checks that `x` and `y` are numeric and of the same length
#' (length must be >2). If the checks pass, it calls the compiled C++ function
#' `SimpLinCpp` to perform the regression efficiently.
#'
#'@examples
#' # Example usage:
#' x <- 1:10
#' y <- 2 * x + rnorm(10)
#' result <- SimpLinR(x, y)
#' print(result$coefficients)
#' print(result$b0conf)
#' print(result$b1conf)
#'
#' @export

SimpLinR <- function(x, y){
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
