using TMPro;
using Unity.MLAgents;
using Unity.MLAgents.Actuators;
using Unity.MLAgents.Sensors;
using UnityEditor.PackageManager;
using UnityEngine;

public class LineFollowerAgent : Agent
{
    int CurrentEpisode;
    float CumulativeReward;

    public Transform start;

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
    public float lateralSlip = 0.2f;
    [Range(0, 1)]
    public float longitudinalSlip = 0.95f;

    float currentSpeedL, currentSpeedR;

    [Header("Sensors")]
    public Transform[] sensors = new Transform[11];

    RaycastHit[] hit = new RaycastHit[11];
    public Texture2D trackTexture;
    int[] sensorReading = new int[11];

    float sensorError;
    int sensorCount;

    [Header("Checkpoints")]
    public GameObject[] checkpoints = new GameObject[10];
    public Material red;
    public Material green;

    float lastError;
    float lastOutSensor = 0;
    int active = 0;

    int cnt = 0;

    public override void Initialize()
    {
        CurrentEpisode = 0;
        CumulativeReward = 0f;
    }

    public override void OnEpisodeBegin()// Reset Robot
    {
        lastOutSensor = 0;
        cnt = 0;
        CurrentEpisode++;
        CumulativeReward = 0f;
        this.transform.position = start.position;
        this.transform.rotation = start.rotation;

        for(int i = 0; i < 10; i++)
        {
            checkpoints[i].tag = "CP";
            checkpoints[i].GetComponent<Renderer>().material = green;
        }

        rb.angularVelocity = new Vector3(0,0,0);
        rb.linearVelocity = new Vector3(0, 0, 0);
    }

    public override void CollectObservations(VectorSensor sensor)// Ce vede robotul
    {
        //Center
        for(int i = 1;i < 10; i++)
        {
            sensor.AddObservation(sensorReading[i]);
        }
        //Extreme
        if(active == 0)
            sensor.AddObservation(lastOutSensor);
        else
            sensor.AddObservation(0);

        //Wheel Power
        sensor.AddObservation(currentSpeedL);
        sensor.AddObservation(currentSpeedR);
    }

    public override void OnActionReceived(ActionBuffers actions)
    {
        MoveAgent(actions.ContinuousActions);
        
        //AddReward(sensorError);
        
        float forwardVelocity = Vector3.Dot(rb.linearVelocity, transform.forward);
        float progressReward;
        if (sensorCount == 1)
            progressReward = forwardVelocity * sensorError;
        else
            progressReward = -3;
        AddReward(progressReward);

        CumulativeReward = GetCumulativeReward();
    }

    public override void Heuristic(in ActionBuffers actionsOut)
    {
        var continuousActions = actionsOut.ContinuousActions;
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

        continuousActions[0] = leftInput;
        continuousActions[1] = rightInput;
    }
    

    public void MoveAgent(ActionSegment<float> act)
    {
        var leftPower = act[0] * 0.3f;
        var rightPower = act[1] * 0.3f;

        currentSpeedL = leftPower;
        currentSpeedR = rightPower;

        MoveRobot(leftPower, rightPower);
    }

    public void FixedUpdate()
    {
        ReadSensors();
        checkExtreme();
    }
    
    public void checkExtreme()
    {
        if (Physics.Raycast(sensors[0].position, transform.TransformDirection(Vector3.down), out hit[0], 20f))
        {
            Vector2 uv = hit[0].textureCoord;
            Color pixelColor = trackTexture.GetPixelBilinear(uv.x, uv.y);
            float brightness = (pixelColor.r + pixelColor.g + pixelColor.b) / 3f;

            if (brightness < 0.5f)
            {
                lastOutSensor = -1;
            }
        }

        if (Physics.Raycast(sensors[10].position, transform.TransformDirection(Vector3.down), out hit[10], 20f))
        {
            Vector2 uv = hit[10].textureCoord;
            Color pixelColor = trackTexture.GetPixelBilinear(uv.x, uv.y);
            float brightness = (pixelColor.r + pixelColor.g + pixelColor.b) / 3f;

            if (brightness < 0.5f)
            {
                lastOutSensor = 1;
            }
        }

        Debug.Log(lastOutSensor);
    }

    public void ReadSensors()
    {
        float[] weight = { 0,-5, -3, -2, -1, 0, 1, 2, 3, 5 };
        float error = 0;
        active = 0;
        int activation = 0;
        bool isCenter = false;

        for (int i = 1; i < 10; i++)
        {
            if (Physics.Raycast(sensors[i].position, transform.TransformDirection(Vector3.down), out hit[i], 20f))
            {
                Vector2 uv = hit[i].textureCoord;
                Color pixelColor = trackTexture.GetPixelBilinear(uv.x, uv.y);
                float brightness = (pixelColor.r + pixelColor.g + pixelColor.b) / 3f;

                if (brightness < 0.5f)
                {
                    sensorReading[i] = 1;
                    error += weight[i];
                    active++;
                }
                else
                {
                    sensorReading[i] = 0;
                }
            }
            else
            {
                sensorReading[i] = 0;
            }
            
        }

        if (active > 0)
        {
            float lineError = Mathf.Abs(error / active);
            sensorError = (5f - lineError);
            sensorCount = 1;
        }
        else
        {
            sensorCount = 0;
            sensorError = -10f;
        }
       
    }

    public void MoveRobot(float leftInput, float rightInput)
    {
        Vector3 localVelocity = transform.InverseTransformDirection(rb.linearVelocity);
        localVelocity.x *= lateralSlip;
        localVelocity.z *= longitudinalSlip;
        rb.linearVelocity = transform.TransformDirection(localVelocity);

        rb.AddForceAtPosition(transform.forward * leftInput * motorAcceleration, leftWheel.position, ForceMode.Acceleration);
        rb.AddForceAtPosition(transform.forward * rightInput * motorAcceleration, rightWheel.position, ForceMode.Acceleration);

        float turnInput = (rightInput - leftInput) ;
        float targetAngularVelocity = turnInput * maxAngularVelocity;

        Vector3 angularVelocity = rb.angularVelocity;

        angularVelocity.y = Mathf.MoveTowards(angularVelocity.y, targetAngularVelocity, 100);
        rb.angularVelocity = angularVelocity;
    }

    public void OnTriggerEnter(Collider other)
    {
        if(other.gameObject.tag == "CP")
        {
            AddReward(40);
            other.gameObject.GetComponent<Renderer>().material = red;
            other.gameObject.tag = "Barrier";
        }
        else if (other.gameObject.tag == "Passed")
        {
            AddReward(-15);
        }else if (other.gameObject.tag == "Barrier")
        {
            AddReward(-300);
            EndEpisode();
        }

        if (other.gameObject.tag == "Finish")
        {
            AddReward(300);
            EndEpisode();
        }
    }
}
