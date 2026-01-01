#ifndef KV_STORE_H
#define KV_STORE_H


struct Coord {
   int x ;
   int y ;
} ;


/**
 * @brief This call initializes the key-value1-value2-value3 item service.
 * All previously stored tuples are destroyed by this service.
 * 
 * @return int The function returns 0 on success and -1 on error.
 * @retval 0 on success.
 * @retval -1 on error.
 */
int destroy(void);

/**
 * @brief This service inserts the element <key, value1, value2, value3>.
 * The vector corresponding to value 2 will be given by the dimension of the vector (N_Value2) and
 * the vector itself (V_value2).
 * The service returns 0 on successful insertion and -1 on error.
 * It is considered an error to attempt to insert an already existing key or
 * if N_value2 is out of range. In this case, -1 will be returned, and no insertion will occur.
 * Any communication error will also be considered an error.
 * 
 * 
 * @param key The key.
 * @param value1   value1 [256].
 * @param N_value2 dimension of vector V_value2 [1-32].
 * @param V_value2 vector of doubles [32].
 * @param value3   Coord structure.
 * @return int The service returns 0 on successful insertion and -1 on error.
 * @retval 0 on successful insertion.
 * @retval -1 on error.
 */
int set_value(int key, char *value1, int N_value2, double *V_value2, struct Coord value3);

/**
 * @brief This service retrieves the values associated with the key.
 * The associated character string is returned in value1.
 * N_value2 returns the dimension of the vector associated with value 2, and V_value2 returns the vector components.
 * Both value1 and V_value2 must have reserved space to store the maximum number
 * of possible elements (256 for the character string and 32 for the double vector).
 * The function returns 0 on success and -1 on error, for example,
 * if no element with that key exists or if a communication error occurs.
 * 
 * 
 * @param key The key.
 * @param value1   value1 [256].
 * @param N_value2 dimension of vector V_value2 [1-32] by reference.
 * @param V_value2 vector of doubles [32].
 * @param value3   Coord structure by reference.
 * @return int The service returns 0 on success and -1 on error.
 * @retval 0 on success.
 * @retval -1 on error.
 */
int get_value(int key, char *value1, int *N_value2, double *V_value2, struct Coord *value3);

/**
 * @brief This service allows modifying the values associated with the key.
 * The function returns 0 on success and -1 on error, for example,
 * if no element with that key exists or if a communication error occurs.
 * -1 will also be returned if N_value2 is out of range.
 * 
 * 
 * @param key The key.
 * @param value1   value1 [256].
 * @param N_value2 dimension of vector V_value2 [1-32].
 * @param V_value2 vector of doubles [32].
 * @param value3   Coord structure.
 * @return int The service returns 0 on success and -1 on error.
 * @retval 0 on successful modification.
 * @retval -1 on error.
 */
int modify_value(int key, char *value1, int N_value2, double *V_value2, struct Coord value3);

/**
 * @brief This service allows deleting the element whose key is key.
 * The function returns 0 on success and -1 on error.
 * If the key does not exist, -1 is also returned.
 * 
 * @param key The key.
 * @return int The function returns 0 on success and -1 on error.
 * @retval 0 on success.
 * @retval -1 on error.
 */
int delete_key(int key);

/**
 * @brief This service allows determining if an element with key exists.
 * The function returns 1 if it exists and 0 if it does not.
 * In case of error, -1 is returned. An error can occur in this case due to a communication problem.
 * 
 * @param key The key.
 * @return int The function returns 1 if it exists and 0 if it does not. In case of error, -1 is returned.
 * @retval 1 if it exists.
 * @retval 0 if it does not exist.
 * @retval -1 on error.
 */
int exist(int key);

#endif
