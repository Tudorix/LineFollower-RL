using UnityEngine;

public class DIfferentialDrive : MonoBehaviour
{
    [Header("References")]
    public Rigidbody rb;

    [Header("Dimensions")]
    public float wheelDistance = 0.12f;

    [Header("Motor")]
    public float motorAcceleration = 40f;
    public Transform rightWheel;
    public Transform leftWheel;

    [Header("Turning")]
    public float maxAngularVelocity = 15f; // rad/s
    public float angularAcceleration = 100f;

    [Header("Grip")]
    [Range(0, 1)]
    public float lateralSlip = 0.15f;
    [Range(0, 1)]
    public float longitudinalSlip = 0.95f;

    void FixedUpdate()
    {
        float leftInput = 0;
        float rightInput = 0;

        if (Input.GetKey(KeyCode.W))
            leftInput = 1f;

        if (Input.GetKey(KeyCode.S))
            leftInput = -1f;

        if (Input.GetKey(KeyCode.UpArrow))
            rightInput = 1f;

        if (Input.GetKey(KeyCode.DownArrow))
            rightInput = -1f;

        Vector3 localVelocity = transform.InverseTransformDirection(rb.linearVelocity);
        localVelocity.x *= lateralSlip;
        localVelocity.z *= longitudinalSlip;
        rb.linearVelocity = transform.TransformDirection(localVelocity);

        rb.AddForceAtPosition(transform.forward * leftInput * motorAcceleration, leftWheel.position, ForceMode.Acceleration);
        rb.AddForceAtPosition(transform.forward * rightInput * motorAcceleration, rightWheel.position, ForceMode.Acceleration);

        float turnInput = rightInput - leftInput; 
        float targetAngularVelocity = turnInput * maxAngularVelocity;

        Vector3 angularVelocity = rb.angularVelocity;

        angularVelocity.y = Mathf.MoveTowards(angularVelocity.y, targetAngularVelocity, angularAcceleration * Time.fixedDeltaTime);
        rb.angularVelocity = angularVelocity;
    }
}