SAMPLE_TEST_INPUT_DIR=./sample/input
SAMPLE_TEST_EXPECTED_DIR=./sample/expected
SAMPLE_TEST_OUTPUT_DIR=./sample/output


BUILD_DIR=./build
MATH_APP=$BUILD_DIR/math_exp_eval-app
STACK_APP=$BUILD_DIR/stack-app
QUEUE_APP=$BUILD_DIR/queue-app
CHECKOUT_APP=$BUILD_DIR/super_mart_checkout-app


if [[ -d $SAMPLE_TEST_OUTPUT_DIR ]]
then
    rm -rf $SAMPLE_TEST_OUTPUT_DIR
fi

mkdir -p $SAMPLE_TEST_OUTPUT_DIR


NUM_MATH_TESTS=$(ls $SAMPLE_TEST_INPUT_DIR/math*.txt | wc -l)
NUM_QUEUE_TESTS=$(ls $SAMPLE_TEST_INPUT_DIR/queue*.txt | wc -l)
NUM_STACK_TESTS=$(ls $SAMPLE_TEST_INPUT_DIR/stack*.txt | wc -l)
NUM_CHECKOUT_TESTS=$(ls $SAMPLE_TEST_INPUT_DIR/checkout*.txt | wc -l)

NUM_PASSED_MATH_TESTS=0
if [ -f $MATH_APP ]; then
  for test in $SAMPLE_TEST_INPUT_DIR/math*.txt; do
    TESTNAME=$(basename $test)
    $MATH_APP $SAMPLE_TEST_INPUT_DIR/$TESTNAME > $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME

    # Get differences between outputs
    diff -ZB $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME $SAMPLE_TEST_EXPECTED_DIR/$TESTNAME >/dev/null 2>&1
    status=$?
    if [ "$status" == "0" ]; then
      NUM_PASSED_MATH_TESTS=$(( NUM_PASSED_MATH_TESTS + 1 ))
    else
      echo "Failed test $TESTNAME"
    fi
  done
fi

NUM_PASSED_QUEUE_TESTS=0
if [ -f $QUEUE_APP ]; then
  for test in $SAMPLE_TEST_INPUT_DIR/queue*.txt; do
    TESTNAME=$(basename $test)
    $QUEUE_APP < $SAMPLE_TEST_INPUT_DIR/$TESTNAME > $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME

    # Get differences between outputs
    diff -ZB $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME $SAMPLE_TEST_EXPECTED_DIR/$TESTNAME >/dev/null 2>&1
    status=$?
    if [ "$status" == "0" ]; then
      NUM_PASSED_QUEUE_TESTS=$(( NUM_PASSED_QUEUE_TESTS + 1 ))
    else
      echo "Failed test $TESTNAME"
    fi
  done
fi

NUM_PASSED_STACK_TESTS=0
if [ -f $STACK_APP ]; then
  for test in $SAMPLE_TEST_INPUT_DIR/stack*.txt; do
    TESTNAME=$(basename $test)
    $STACK_APP < $SAMPLE_TEST_INPUT_DIR/$TESTNAME > $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME

    # Get differences between outputs
    diff -ZB $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME $SAMPLE_TEST_EXPECTED_DIR/$TESTNAME >/dev/null 2>&1
    status=$?
    if [ "$status" == "0" ]; then
      NUM_PASSED_STACK_TESTS=$(( NUM_PASSED_STACK_TESTS + 1 ))
    else
      echo "Failed test $TESTNAME"
    fi
  done
fi

NUM_PASSED_CHECKOUT_TESTS=0
if [ -f $CHECKOUT_APP ]; then
  for test in $SAMPLE_TEST_INPUT_DIR/checkout*.txt; do
    TESTNAME=$(basename $test)
    $CHECKOUT_APP < $SAMPLE_TEST_INPUT_DIR/$TESTNAME > $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME

    # Get differences between outputs
    diff -ZB $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME $SAMPLE_TEST_EXPECTED_DIR/$TESTNAME >/dev/null 2>&1
    status=$?
    if [ "$status" == "0" ]; then
      NUM_PASSED_CHECKOUT_TESTS=$(( NUM_PASSED_CHECKOUT_TESTS + 1 ))
    else
      echo "Failed test $TESTNAME"
    fi
  done
fi

echo
echo ==================================================
echo "Part 1: Queue"
echo "Passed $NUM_PASSED_QUEUE_TESTS / $NUM_QUEUE_TESTS tests"
echo ==================================================
echo "Part 2: Stack"
echo "Passed $NUM_PASSED_STACK_TESTS / $NUM_STACK_TESTS tests"
echo ==================================================
echo "Part 3: Math Exp Eval"
echo "Passed $NUM_PASSED_MATH_TESTS / $NUM_MATH_TESTS tests"
echo ==================================================
echo "Part 4: Checkout"
echo "Passed $NUM_PASSED_CHECKOUT_TESTS / $NUM_CHECKOUT_TESTS tests"
echo ==================================================
