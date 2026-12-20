
(def lib (dylib/load "./examples/example_lib"))

(println "pi_value =" (dylib/var-float lib "pi_value"))

(def hello-fn (dylib/func lib "print_hello_world" "() -> void"))
(def str-fn (dylib/func lib "hello_world" "() -> *char"))
(def add-fn (dylib/func lib "add_b" "(double, double) -> double"))
(def print-fn (dylib/func lib "print_str" "(*char) -> void"))

(dylib/call hello-fn)

(def s (dylib/call-string str-fn))
(println s)

(def v (dylib/call-float add-fn 1.0 2.0))
(println v)

(dylib/call print-fn "Hello from jclj!")