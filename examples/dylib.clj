
(def lib (dylib/load "./examples/example_lib"))

(println "pi_value =" (dylib/var-float lib "pi_value"))