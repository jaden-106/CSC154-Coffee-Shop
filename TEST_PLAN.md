# Test Plan — Campus Coffee Shop Ordering System (C++)

**Environment:** C++11 or later; compile and run using the instructions in README.md.

| ID | Feature | Test steps / input | Expected result |
|---|---|---|---|
| TC-01 | Customer places valid order | Select Customer > Place order; enter `1,2` for Coffee and Latte. | Order is created with a unique number, total of $6.25, and Pending status. |
| TC-02 | Invalid menu selection | Select Customer > Place order; enter `99`. | Invalid-selection message appears and no order is created. |
| TC-03 | Non-numeric input | At the main menu, enter `hello`. | Invalid-input message appears; program continues without crashing. |
| TC-04 | Barista completes order | Create an order, select Barista > Mark order completed, and enter the displayed order number. | That order's status changes from Pending to Completed. |
| TC-05 | Manager rejects invalid price | Select Manager > Add item; enter `Mocha` and then `free` for the price. | Invalid-price message appears and Mocha is not added. |

## Test execution record
Run each test yourself. Record the observed output and mark Pass only after
confirming that it matches the expected result.

| ID | Actual result | Pass/Fail | Notes |
|---|---|---|---|
| TC-01 | __________________ | ______ | __________________ |
| TC-02 | __________________ | ______ | __________________ |
| TC-03 | __________________ | ______ | __________________ |
| TC-04 | __________________ | ______ | __________________ |
| TC-05 | __________________ | ______ | __________________ |

